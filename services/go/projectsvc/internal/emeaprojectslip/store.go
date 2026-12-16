// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectslip

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads emea project slip data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaProjectSlipBySlipNo returns every emea project slip matching the slip no.
func (s *Store) FindEmeaProjectSlipBySlipNo(ctx context.Context, slipNo string) ([]EmeaProjectSlip, error) {
	const q = `SELECT slip_no, project_ref, currency_code, quantity, port_of_loading, created_by
		FROM qnm.emea_project_slip WHERE slip_no = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, slipNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectSlipBySlipNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectSlip
	for rows.Next() {
		var r EmeaProjectSlip
		if err := rows.Scan(&r.SlipNo, &r.ProjectRef, &r.CurrencyCode, &r.Quantity, &r.PortOfLoading, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectSlipByProjectRef returns every emea project slip matching the project ref.
func (s *Store) FindEmeaProjectSlipByProjectRef(ctx context.Context, projectRef string) ([]EmeaProjectSlip, error) {
	const q = `SELECT slip_no, project_ref, currency_code, quantity, port_of_loading, created_by
		FROM qnm.emea_project_slip WHERE project_ref = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, projectRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectSlipByProjectRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectSlip
	for rows.Next() {
		var r EmeaProjectSlip
		if err := rows.Scan(&r.SlipNo, &r.ProjectRef, &r.CurrencyCode, &r.Quantity, &r.PortOfLoading, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

