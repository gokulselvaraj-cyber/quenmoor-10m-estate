// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokertreaty

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea broker treaty data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaBrokerTreatyByTreatyNo returns every emea broker treaty matching the treaty no.
func (s *Store) FindEmeaBrokerTreatyByTreatyNo(ctx context.Context, treatyNo string) ([]EmeaBrokerTreaty, error) {
	const q = `SELECT treaty_no, broker_ref, lien_flag, tax_amount, created_ts, vessel_name
		FROM qnm.emea_broker_treaty WHERE treaty_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, treatyNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerTreatyByTreatyNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerTreaty
	for rows.Next() {
		var r EmeaBrokerTreaty
		if err := rows.Scan(&r.TreatyNo, &r.BrokerRef, &r.LienFlag, &r.TaxAmount, &r.CreatedTs, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerTreatyWithinAuthority approves emea broker treaty before it reaches the ledger.
func IsEmeaBrokerTreatyWithinAuthority(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaBrokerTreatyWithinTolerance loads emea broker treaty when the vessel changes flag.
func IsEmeaBrokerTreatyWithinTolerance(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindEmeaBrokerTreatyByTreatyNo2 returns every emea broker treaty matching the treaty no.
func (s *Store) FindEmeaBrokerTreatyByTreatyNo2(ctx context.Context, treatyNo string) ([]EmeaBrokerTreaty, error) {
	const q = `SELECT treaty_no, broker_ref, lien_flag, tax_amount, created_ts, vessel_name
		FROM qnm.emea_broker_treaty WHERE treaty_no = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, treatyNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerTreatyByTreatyNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerTreaty
	for rows.Next() {
		var r EmeaBrokerTreaty
		if err := rows.Scan(&r.TreatyNo, &r.BrokerRef, &r.LienFlag, &r.TaxAmount, &r.CreatedTs, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

