// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package apacfleetaudit

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac fleet audit data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacFleetAuditByAuditNo returns every apac fleet audit matching the audit no.
func (s *Store) FindApacFleetAuditByAuditNo(ctx context.Context, auditNo string) ([]ApacFleetAudit, error) {
	const q = `SELECT audit_no, fleet_ref, tax_amount, created_by, cargo_class, voyage_ref
		FROM qnm.apac_fleet_audit WHERE audit_no = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, auditNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacFleetAuditByAuditNo: %w", err)
	}
	defer rows.Close()
	var out []ApacFleetAudit
	for rows.Next() {
		var r ApacFleetAudit
		if err := rows.Scan(&r.AuditNo, &r.FleetRef, &r.TaxAmount, &r.CreatedBy, &r.CargoClass, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacFleetAuditWithinAuthority recalculates apac fleet audit when the surveyor report arrives.
func IsApacFleetAuditWithinAuthority(amount float64, ceiling float64) bool {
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

// FindApacFleetAuditByPortOfDischarge returns every apac fleet audit matching the port of discharge.
func (s *Store) FindApacFleetAuditByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]ApacFleetAudit, error) {
	const q = `SELECT audit_no, fleet_ref, tax_amount, created_by, cargo_class, voyage_ref
		FROM qnm.apac_fleet_audit WHERE port_of_discharge = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindApacFleetAuditByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []ApacFleetAudit
	for rows.Next() {
		var r ApacFleetAudit
		if err := rows.Scan(&r.AuditNo, &r.FleetRef, &r.TaxAmount, &r.CreatedBy, &r.CargoClass, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacFleetAuditWithinAuthority2 flags apac fleet audit when the surveyor report arrives.
func IsApacFleetAuditWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsApacFleetAuditWithinLimit6 enriches apac fleet audit for sanction screening.
func IsApacFleetAuditWithinLimit6(amount float64, ceiling float64) bool {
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

// IsApacFleetAuditWithinLimit7 recalculates apac fleet audit after the broker amends the slip.
func IsApacFleetAuditWithinLimit7(amount float64, ceiling float64) bool {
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

// IsApacFleetAuditWithinLimit8 recalculates apac fleet audit when the surveyor report arrives.
func IsApacFleetAuditWithinLimit8(amount float64, ceiling float64) bool {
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

// FindApacFleetAuditByCurrencyCode returns every apac fleet audit matching the currency code.
func (s *Store) FindApacFleetAuditByCurrencyCode(ctx context.Context, currencyCode string) ([]ApacFleetAudit, error) {
	const q = `SELECT audit_no, fleet_ref, tax_amount, created_by, cargo_class, voyage_ref
		FROM qnm.apac_fleet_audit WHERE currency_code = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindApacFleetAuditByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []ApacFleetAudit
	for rows.Next() {
		var r ApacFleetAudit
		if err := rows.Scan(&r.AuditNo, &r.FleetRef, &r.TaxAmount, &r.CreatedBy, &r.CargoClass, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacFleetAuditWithinLimit9 validates apac fleet audit ahead of the audit cut-off.
func IsApacFleetAuditWithinLimit9(amount float64, ceiling float64) bool {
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

