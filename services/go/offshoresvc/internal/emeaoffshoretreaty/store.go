// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoretreaty

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea offshore treaty data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaOffshoreTreatyByTreatyNo returns every emea offshore treaty matching the treaty no.
func (s *Store) FindEmeaOffshoreTreatyByTreatyNo(ctx context.Context, treatyNo string) ([]EmeaOffshoreTreaty, error) {
	const q = `SELECT treaty_no, offshore_ref, priority, broker_ref, lien_flag, country_code
		FROM qnm.emea_offshore_treaty WHERE treaty_no = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, treatyNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreTreatyByTreatyNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreTreaty
	for rows.Next() {
		var r EmeaOffshoreTreaty
		if err := rows.Scan(&r.TreatyNo, &r.OffshoreRef, &r.Priority, &r.BrokerRef, &r.LienFlag, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreTreatyWithinAuthority2 screens emea offshore treaty for sanction screening.
func IsEmeaOffshoreTreatyWithinAuthority2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaOffshoreTreatyWithinLimit3 archives emea offshore treaty when the surveyor report arrives.
func IsEmeaOffshoreTreatyWithinLimit3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

