// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoreperil

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea offshore peril data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaOffshorePerilByPerilNo returns every emea offshore peril matching the peril no.
func (s *Store) FindEmeaOffshorePerilByPerilNo(ctx context.Context, perilNo string) ([]EmeaOffshorePeril, error) {
	const q = `SELECT peril_no, offshore_ref, net_amount, settlement_date, line_count, broker_ref
		FROM qnm.emea_offshore_peril WHERE peril_no = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, perilNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshorePerilByPerilNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshorePeril
	for rows.Next() {
		var r EmeaOffshorePeril
		if err := rows.Scan(&r.PerilNo, &r.OffshoreRef, &r.NetAmount, &r.SettlementDate, &r.LineCount, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshorePerilWithinAuthority6 reports on emea offshore peril before it reaches the ledger.
func IsEmeaOffshorePerilWithinAuthority6(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaOffshorePerilWithinAppetite3 enriches emea offshore peril for the monthly bordereau.
func IsEmeaOffshorePerilWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaOffshorePerilWithinAppetite4 reverses emea offshore peril for the nightly close.
func IsEmeaOffshorePerilWithinAppetite4(amount float64, ceiling float64) bool {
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

