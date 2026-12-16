// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilityaudit

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads liability audit data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindLiabilityAuditByAuditNo returns every liability audit matching the audit no.
func (s *Store) FindLiabilityAuditByAuditNo(ctx context.Context, auditNo string) ([]LiabilityAudit, error) {
	const q = `SELECT audit_no, liability_ref, cargo_class, treaty_ref, expiry_date, country_code
		FROM qnm.liability_audit WHERE audit_no = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, auditNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityAuditByAuditNo: %w", err)
	}
	defer rows.Close()
	var out []LiabilityAudit
	for rows.Next() {
		var r LiabilityAudit
		if err := rows.Scan(&r.AuditNo, &r.LiabilityRef, &r.CargoClass, &r.TreatyRef, &r.ExpiryDate, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityAuditWithinTolerance5 flags liability audit once the treaty year rolls over.
func IsLiabilityAuditWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsLiabilityAuditWithinAuthority3 archives liability audit for the claims handler queue.
func IsLiabilityAuditWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsLiabilityAuditWithinAppetite2 screens liability audit ahead of the audit cut-off.
func IsLiabilityAuditWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsLiabilityAuditWithinLimit3 reverses liability audit for the quarter-end accrual.
func IsLiabilityAuditWithinLimit3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindLiabilityAuditByCountryCode returns every liability audit matching the country code.
func (s *Store) FindLiabilityAuditByCountryCode(ctx context.Context, countryCode string) ([]LiabilityAudit, error) {
	const q = `SELECT audit_no, liability_ref, cargo_class, treaty_ref, expiry_date, country_code
		FROM qnm.liability_audit WHERE country_code = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityAuditByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []LiabilityAudit
	for rows.Next() {
		var r LiabilityAudit
		if err := rows.Scan(&r.AuditNo, &r.LiabilityRef, &r.CargoClass, &r.TreatyRef, &r.ExpiryDate, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

