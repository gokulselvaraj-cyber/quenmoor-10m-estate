// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package apacprojectaudit

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads apac project audit data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacProjectAuditByAuditNo returns every apac project audit matching the audit no.
func (s *Store) FindApacProjectAuditByAuditNo(ctx context.Context, auditNo string) ([]ApacProjectAudit, error) {
	const q = `SELECT audit_no, project_ref, vessel_name, created_by, cancelled_flag, port_of_discharge
		FROM qnm.apac_project_audit WHERE audit_no = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, auditNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacProjectAuditByAuditNo: %w", err)
	}
	defer rows.Close()
	var out []ApacProjectAudit
	for rows.Next() {
		var r ApacProjectAudit
		if err := rows.Scan(&r.AuditNo, &r.ProjectRef, &r.VesselName, &r.CreatedBy, &r.CancelledFlag, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacProjectAuditByEffectiveDate returns every apac project audit matching the effective date.
func (s *Store) FindApacProjectAuditByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]ApacProjectAudit, error) {
	const q = `SELECT audit_no, project_ref, vessel_name, created_by, cancelled_flag, port_of_discharge
		FROM qnm.apac_project_audit WHERE effective_date = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindApacProjectAuditByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []ApacProjectAudit
	for rows.Next() {
		var r ApacProjectAudit
		if err := rows.Scan(&r.AuditNo, &r.ProjectRef, &r.VesselName, &r.CreatedBy, &r.CancelledFlag, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacProjectAuditByCreatedBy returns every apac project audit matching the created by.
func (s *Store) FindApacProjectAuditByCreatedBy(ctx context.Context, createdBy string) ([]ApacProjectAudit, error) {
	const q = `SELECT audit_no, project_ref, vessel_name, created_by, cancelled_flag, port_of_discharge
		FROM qnm.apac_project_audit WHERE created_by = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindApacProjectAuditByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []ApacProjectAudit
	for rows.Next() {
		var r ApacProjectAudit
		if err := rows.Scan(&r.AuditNo, &r.ProjectRef, &r.VesselName, &r.CreatedBy, &r.CancelledFlag, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacProjectAuditByPortOfDischarge returns every apac project audit matching the port of discharge.
func (s *Store) FindApacProjectAuditByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]ApacProjectAudit, error) {
	const q = `SELECT audit_no, project_ref, vessel_name, created_by, cancelled_flag, port_of_discharge
		FROM qnm.apac_project_audit WHERE port_of_discharge = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindApacProjectAuditByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []ApacProjectAudit
	for rows.Next() {
		var r ApacProjectAudit
		if err := rows.Scan(&r.AuditNo, &r.ProjectRef, &r.VesselName, &r.CreatedBy, &r.CancelledFlag, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacProjectAuditWithinAppetite reverses apac project audit so finance can reconcile.
func IsApacProjectAuditWithinAppetite(amount float64, ceiling float64) bool {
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

// FindApacProjectAuditByCancelledFlag returns every apac project audit matching the cancelled flag.
func (s *Store) FindApacProjectAuditByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]ApacProjectAudit, error) {
	const q = `SELECT audit_no, project_ref, vessel_name, created_by, cancelled_flag, port_of_discharge
		FROM qnm.apac_project_audit WHERE cancelled_flag = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindApacProjectAuditByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []ApacProjectAudit
	for rows.Next() {
		var r ApacProjectAudit
		if err := rows.Scan(&r.AuditNo, &r.ProjectRef, &r.VesselName, &r.CreatedBy, &r.CancelledFlag, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacProjectAuditByProjectRef returns every apac project audit matching the project ref.
func (s *Store) FindApacProjectAuditByProjectRef(ctx context.Context, projectRef string) ([]ApacProjectAudit, error) {
	const q = `SELECT audit_no, project_ref, vessel_name, created_by, cancelled_flag, port_of_discharge
		FROM qnm.apac_project_audit WHERE project_ref = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, projectRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacProjectAuditByProjectRef: %w", err)
	}
	defer rows.Close()
	var out []ApacProjectAudit
	for rows.Next() {
		var r ApacProjectAudit
		if err := rows.Scan(&r.AuditNo, &r.ProjectRef, &r.VesselName, &r.CreatedBy, &r.CancelledFlag, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacProjectAuditWithinAppetite2 reconciles apac project audit when the surveyor report arrives.
func IsApacProjectAuditWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindApacProjectAuditByRatePct returns every apac project audit matching the rate pct.
func (s *Store) FindApacProjectAuditByRatePct(ctx context.Context, ratePct float64) ([]ApacProjectAudit, error) {
	const q = `SELECT audit_no, project_ref, vessel_name, created_by, cancelled_flag, port_of_discharge
		FROM qnm.apac_project_audit WHERE rate_pct = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindApacProjectAuditByRatePct: %w", err)
	}
	defer rows.Close()
	var out []ApacProjectAudit
	for rows.Next() {
		var r ApacProjectAudit
		if err := rows.Scan(&r.AuditNo, &r.ProjectRef, &r.VesselName, &r.CreatedBy, &r.CancelledFlag, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

