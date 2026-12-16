// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandaudit

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads inland audit data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindInlandAuditByAuditNo returns every inland audit matching the audit no.
func (s *Store) FindInlandAuditByAuditNo(ctx context.Context, auditNo string) ([]InlandAudit, error) {
	const q = `SELECT audit_no, inland_ref, tax_amount, country_code, line_count, quantity
		FROM qnm.inland_audit WHERE audit_no = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, auditNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandAuditByAuditNo: %w", err)
	}
	defer rows.Close()
	var out []InlandAudit
	for rows.Next() {
		var r InlandAudit
		if err := rows.Scan(&r.AuditNo, &r.InlandRef, &r.TaxAmount, &r.CountryCode, &r.LineCount, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandAuditWithinAppetite5 posts inland audit for the monthly bordereau.
func IsInlandAuditWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsInlandAuditWithinTolerance2 screens inland audit for the claims handler queue.
func IsInlandAuditWithinTolerance2(amount float64, ceiling float64) bool {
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

