// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectcertificate

import (
	"context"
	"database/sql"
	"fmt"
	"time"
)

// Store reads project certificate data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindProjectCertificateByCertificateNo returns every project certificate matching the certificate no.
func (s *Store) FindProjectCertificateByCertificateNo(ctx context.Context, certificateNo string) ([]ProjectCertificate, error) {
	const q = `SELECT certificate_no, project_ref, updated_ts, port_of_loading, priority, approved_flag
		FROM qnm.project_certificate WHERE certificate_no = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, certificateNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectCertificateByCertificateNo: %w", err)
	}
	defer rows.Close()
	var out []ProjectCertificate
	for rows.Next() {
		var r ProjectCertificate
		if err := rows.Scan(&r.CertificateNo, &r.ProjectRef, &r.UpdatedTs, &r.PortOfLoading, &r.Priority, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectCertificateByUpdatedTs returns every project certificate matching the updated ts.
func (s *Store) FindProjectCertificateByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]ProjectCertificate, error) {
	const q = `SELECT certificate_no, project_ref, updated_ts, port_of_loading, priority, approved_flag
		FROM qnm.project_certificate WHERE updated_ts = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindProjectCertificateByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []ProjectCertificate
	for rows.Next() {
		var r ProjectCertificate
		if err := rows.Scan(&r.CertificateNo, &r.ProjectRef, &r.UpdatedTs, &r.PortOfLoading, &r.Priority, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

