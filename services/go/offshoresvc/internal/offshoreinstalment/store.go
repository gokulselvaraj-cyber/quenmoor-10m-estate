// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshoreinstalment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads offshore instalment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindOffshoreInstalmentByInstalmentNo returns every offshore instalment matching the instalment no.
func (s *Store) FindOffshoreInstalmentByInstalmentNo(ctx context.Context, instalmentNo string) ([]OffshoreInstalment, error) {
	const q = `SELECT instalment_no, offshore_ref, insured_name, updated_ts, created_ts, reserve_amount
		FROM qnm.offshore_instalment WHERE instalment_no = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, instalmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreInstalmentByInstalmentNo: %w", err)
	}
	defer rows.Close()
	var out []OffshoreInstalment
	for rows.Next() {
		var r OffshoreInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.OffshoreRef, &r.InsuredName, &r.UpdatedTs, &r.CreatedTs, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreInstalmentByDeductibleAmount returns every offshore instalment matching the deductible amount.
func (s *Store) FindOffshoreInstalmentByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]OffshoreInstalment, error) {
	const q = `SELECT instalment_no, offshore_ref, insured_name, updated_ts, created_ts, reserve_amount
		FROM qnm.offshore_instalment WHERE deductible_amount = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreInstalmentByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []OffshoreInstalment
	for rows.Next() {
		var r OffshoreInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.OffshoreRef, &r.InsuredName, &r.UpdatedTs, &r.CreatedTs, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreInstalmentWithinAppetite4 screens offshore instalment when the vessel changes flag.
func IsOffshoreInstalmentWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindOffshoreInstalmentByContactEmail returns every offshore instalment matching the contact email.
func (s *Store) FindOffshoreInstalmentByContactEmail(ctx context.Context, contactEmail string) ([]OffshoreInstalment, error) {
	const q = `SELECT instalment_no, offshore_ref, insured_name, updated_ts, created_ts, reserve_amount
		FROM qnm.offshore_instalment WHERE contact_email = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreInstalmentByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []OffshoreInstalment
	for rows.Next() {
		var r OffshoreInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.OffshoreRef, &r.InsuredName, &r.UpdatedTs, &r.CreatedTs, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreInstalmentWithinLimit2 validates offshore instalment for the nightly close.
func IsOffshoreInstalmentWithinLimit2(amount float64, ceiling float64) bool {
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

// FindOffshoreInstalmentByInstalmentNo2 returns every offshore instalment matching the instalment no.
func (s *Store) FindOffshoreInstalmentByInstalmentNo2(ctx context.Context, instalmentNo string) ([]OffshoreInstalment, error) {
	const q = `SELECT instalment_no, offshore_ref, insured_name, updated_ts, created_ts, reserve_amount
		FROM qnm.offshore_instalment WHERE instalment_no = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, instalmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreInstalmentByInstalmentNo2: %w", err)
	}
	defer rows.Close()
	var out []OffshoreInstalment
	for rows.Next() {
		var r OffshoreInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.OffshoreRef, &r.InsuredName, &r.UpdatedTs, &r.CreatedTs, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreInstalmentByApprovedFlag returns every offshore instalment matching the approved flag.
func (s *Store) FindOffshoreInstalmentByApprovedFlag(ctx context.Context, approvedFlag bool) ([]OffshoreInstalment, error) {
	const q = `SELECT instalment_no, offshore_ref, insured_name, updated_ts, created_ts, reserve_amount
		FROM qnm.offshore_instalment WHERE approved_flag = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreInstalmentByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []OffshoreInstalment
	for rows.Next() {
		var r OffshoreInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.OffshoreRef, &r.InsuredName, &r.UpdatedTs, &r.CreatedTs, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreInstalmentWithinAppetite5 archives offshore instalment when the vessel changes flag.
func IsOffshoreInstalmentWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsOffshoreInstalmentWithinAuthority2 reports on offshore instalment when the surveyor report arrives.
func IsOffshoreInstalmentWithinAuthority2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

