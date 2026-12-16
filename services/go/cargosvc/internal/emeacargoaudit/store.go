// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargoaudit

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea cargo audit data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaCargoAuditByAuditNo returns every emea cargo audit matching the audit no.
func (s *Store) FindEmeaCargoAuditByAuditNo(ctx context.Context, auditNo string) ([]EmeaCargoAudit, error) {
	const q = `SELECT audit_no, cargo_ref, priority, updated_ts, surveyor_ref, lien_flag
		FROM qnm.emea_cargo_audit WHERE audit_no = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, auditNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoAuditByAuditNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoAudit
	for rows.Next() {
		var r EmeaCargoAudit
		if err := rows.Scan(&r.AuditNo, &r.CargoRef, &r.Priority, &r.UpdatedTs, &r.SurveyorRef, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoAuditWithinAppetite4 enriches emea cargo audit when the vessel changes flag.
func IsEmeaCargoAuditWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaCargoAuditWithinAuthority2 allocates emea cargo audit for the claims handler queue.
func IsEmeaCargoAuditWithinAuthority2(amount float64, ceiling float64) bool {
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

