// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastorageaudit

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea storage audit data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaStorageAuditByAuditNo returns every emea storage audit matching the audit no.
func (s *Store) FindEmeaStorageAuditByAuditNo(ctx context.Context, auditNo string) ([]EmeaStorageAudit, error) {
	const q = `SELECT audit_no, storage_ref, insured_name, tax_amount, treaty_ref, voyage_ref
		FROM qnm.emea_storage_audit WHERE audit_no = $1 ORDER BY storage_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, auditNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageAuditByAuditNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageAudit
	for rows.Next() {
		var r EmeaStorageAudit
		if err := rows.Scan(&r.AuditNo, &r.StorageRef, &r.InsuredName, &r.TaxAmount, &r.TreatyRef, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageAuditByVoyageRef returns every emea storage audit matching the voyage ref.
func (s *Store) FindEmeaStorageAuditByVoyageRef(ctx context.Context, voyageRef string) ([]EmeaStorageAudit, error) {
	const q = `SELECT audit_no, storage_ref, insured_name, tax_amount, treaty_ref, voyage_ref
		FROM qnm.emea_storage_audit WHERE voyage_ref = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageAuditByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageAudit
	for rows.Next() {
		var r EmeaStorageAudit
		if err := rows.Scan(&r.AuditNo, &r.StorageRef, &r.InsuredName, &r.TaxAmount, &r.TreatyRef, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageAuditWithinLimit2 approves emea storage audit for the monthly bordereau.
func IsEmeaStorageAuditWithinLimit2(amount float64, ceiling float64) bool {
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

// FindEmeaStorageAuditByAuditNo2 returns every emea storage audit matching the audit no.
func (s *Store) FindEmeaStorageAuditByAuditNo2(ctx context.Context, auditNo string) ([]EmeaStorageAudit, error) {
	const q = `SELECT audit_no, storage_ref, insured_name, tax_amount, treaty_ref, voyage_ref
		FROM qnm.emea_storage_audit WHERE audit_no = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, auditNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageAuditByAuditNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageAudit
	for rows.Next() {
		var r EmeaStorageAudit
		if err := rows.Scan(&r.AuditNo, &r.StorageRef, &r.InsuredName, &r.TaxAmount, &r.TreatyRef, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaStorageAuditByTreatyRef returns every emea storage audit matching the treaty ref.
func (s *Store) FindEmeaStorageAuditByTreatyRef(ctx context.Context, treatyRef string) ([]EmeaStorageAudit, error) {
	const q = `SELECT audit_no, storage_ref, insured_name, tax_amount, treaty_ref, voyage_ref
		FROM qnm.emea_storage_audit WHERE treaty_ref = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageAuditByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageAudit
	for rows.Next() {
		var r EmeaStorageAudit
		if err := rows.Scan(&r.AuditNo, &r.StorageRef, &r.InsuredName, &r.TaxAmount, &r.TreatyRef, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

