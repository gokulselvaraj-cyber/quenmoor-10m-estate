// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package apacbrokerinstalment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac broker instalment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacBrokerInstalmentByInstalmentNo returns every apac broker instalment matching the instalment no.
func (s *Store) FindApacBrokerInstalmentByInstalmentNo(ctx context.Context, instalmentNo string) ([]ApacBrokerInstalment, error) {
	const q = `SELECT instalment_no, broker_ref, gross_amount, port_of_discharge, created_by, cancelled_flag
		FROM qnm.apac_broker_instalment WHERE instalment_no = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, instalmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacBrokerInstalmentByInstalmentNo: %w", err)
	}
	defer rows.Close()
	var out []ApacBrokerInstalment
	for rows.Next() {
		var r ApacBrokerInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.BrokerRef, &r.GrossAmount, &r.PortOfDischarge, &r.CreatedBy, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacBrokerInstalmentWithinAuthority2 reconciles apac broker instalment for the quarter-end accrual.
func IsApacBrokerInstalmentWithinAuthority2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsApacBrokerInstalmentWithinAppetite2 approves apac broker instalment ahead of the audit cut-off.
func IsApacBrokerInstalmentWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsApacBrokerInstalmentWithinTolerance re-rates apac broker instalment ahead of the audit cut-off.
func IsApacBrokerInstalmentWithinTolerance(amount float64, ceiling float64) bool {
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

// IsApacBrokerInstalmentWithinAppetite3 validates apac broker instalment ahead of the audit cut-off.
func IsApacBrokerInstalmentWithinAppetite3(amount float64, ceiling float64) bool {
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

