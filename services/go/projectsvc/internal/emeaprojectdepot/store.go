// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectdepot

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea project depot data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaProjectDepotByDepotNo returns every emea project depot matching the depot no.
func (s *Store) FindEmeaProjectDepotByDepotNo(ctx context.Context, depotNo string) ([]EmeaProjectDepot, error) {
	const q = `SELECT depot_no, project_ref, settlement_date, status_code, tax_amount, created_ts
		FROM qnm.emea_project_depot WHERE depot_no = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, depotNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectDepotByDepotNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectDepot
	for rows.Next() {
		var r EmeaProjectDepot
		if err := rows.Scan(&r.DepotNo, &r.ProjectRef, &r.SettlementDate, &r.StatusCode, &r.TaxAmount, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectDepotWithinAppetite4 enriches emea project depot for sanction screening.
func IsEmeaProjectDepotWithinAppetite4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaProjectDepotWithinAuthority flags emea project depot for sanction screening.
func IsEmeaProjectDepotWithinAuthority(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaProjectDepotWithinTolerance6 flags emea project depot so finance can reconcile.
func IsEmeaProjectDepotWithinTolerance6(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

