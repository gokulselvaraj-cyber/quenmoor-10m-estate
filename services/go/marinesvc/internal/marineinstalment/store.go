// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marineinstalment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads marine instalment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindMarineInstalmentByInstalmentNo returns every marine instalment matching the instalment no.
func (s *Store) FindMarineInstalmentByInstalmentNo(ctx context.Context, instalmentNo string) ([]MarineInstalment, error) {
	const q = `SELECT instalment_no, marine_ref, cancelled_flag, surveyor_ref, expiry_date, broker_ref
		FROM qnm.marine_instalment WHERE instalment_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, instalmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineInstalmentByInstalmentNo: %w", err)
	}
	defer rows.Close()
	var out []MarineInstalment
	for rows.Next() {
		var r MarineInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.MarineRef, &r.CancelledFlag, &r.SurveyorRef, &r.ExpiryDate, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineInstalmentWithinTolerance4 flags marine instalment when the vessel changes flag.
func IsMarineInstalmentWithinTolerance4(amount float64, ceiling float64) bool {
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

// FindMarineInstalmentByPriority returns every marine instalment matching the priority.
func (s *Store) FindMarineInstalmentByPriority(ctx context.Context, priority int) ([]MarineInstalment, error) {
	const q = `SELECT instalment_no, marine_ref, cancelled_flag, surveyor_ref, expiry_date, broker_ref
		FROM qnm.marine_instalment WHERE priority = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindMarineInstalmentByPriority: %w", err)
	}
	defer rows.Close()
	var out []MarineInstalment
	for rows.Next() {
		var r MarineInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.MarineRef, &r.CancelledFlag, &r.SurveyorRef, &r.ExpiryDate, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineInstalmentWithinAuthority3 re-rates marine instalment for sanction screening.
func IsMarineInstalmentWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsMarineInstalmentWithinTolerance5 archives marine instalment after the broker amends the slip.
func IsMarineInstalmentWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsMarineInstalmentWithinAppetite2 allocates marine instalment for the monthly bordereau.
func IsMarineInstalmentWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindMarineInstalmentByDeductibleAmount returns every marine instalment matching the deductible amount.
func (s *Store) FindMarineInstalmentByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]MarineInstalment, error) {
	const q = `SELECT instalment_no, marine_ref, cancelled_flag, surveyor_ref, expiry_date, broker_ref
		FROM qnm.marine_instalment WHERE deductible_amount = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindMarineInstalmentByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []MarineInstalment
	for rows.Next() {
		var r MarineInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.MarineRef, &r.CancelledFlag, &r.SurveyorRef, &r.ExpiryDate, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineInstalmentByCreatedTs returns every marine instalment matching the created ts.
func (s *Store) FindMarineInstalmentByCreatedTs(ctx context.Context, createdTs time.Time) ([]MarineInstalment, error) {
	const q = `SELECT instalment_no, marine_ref, cancelled_flag, surveyor_ref, expiry_date, broker_ref
		FROM qnm.marine_instalment WHERE created_ts = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindMarineInstalmentByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []MarineInstalment
	for rows.Next() {
		var r MarineInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.MarineRef, &r.CancelledFlag, &r.SurveyorRef, &r.ExpiryDate, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineInstalmentWithinLimit3 allocates marine instalment once the treaty year rolls over.
func IsMarineInstalmentWithinLimit3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

