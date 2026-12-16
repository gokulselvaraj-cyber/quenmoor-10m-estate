// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsuranceretrocession

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads reinsurance retrocession data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindReinsuranceRetrocessionByRetrocessionNo returns every reinsurance retrocession matching the retrocession no.
func (s *Store) FindReinsuranceRetrocessionByRetrocessionNo(ctx context.Context, retrocessionNo string) ([]ReinsuranceRetrocession, error) {
	const q = `SELECT retrocession_no, reinsurance_ref, insured_name, net_amount, treaty_ref, broker_ref
		FROM qnm.reinsurance_retrocession WHERE retrocession_no = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, retrocessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceRetrocessionByRetrocessionNo: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceRetrocession
	for rows.Next() {
		var r ReinsuranceRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.ReinsuranceRef, &r.InsuredName, &r.NetAmount, &r.TreatyRef, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceRetrocessionByLienFlag returns every reinsurance retrocession matching the lien flag.
func (s *Store) FindReinsuranceRetrocessionByLienFlag(ctx context.Context, lienFlag bool) ([]ReinsuranceRetrocession, error) {
	const q = `SELECT retrocession_no, reinsurance_ref, insured_name, net_amount, treaty_ref, broker_ref
		FROM qnm.reinsurance_retrocession WHERE lien_flag = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceRetrocessionByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceRetrocession
	for rows.Next() {
		var r ReinsuranceRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.ReinsuranceRef, &r.InsuredName, &r.NetAmount, &r.TreatyRef, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceRetrocessionByLienFlag2 returns every reinsurance retrocession matching the lien flag.
func (s *Store) FindReinsuranceRetrocessionByLienFlag2(ctx context.Context, lienFlag bool) ([]ReinsuranceRetrocession, error) {
	const q = `SELECT retrocession_no, reinsurance_ref, insured_name, net_amount, treaty_ref, broker_ref
		FROM qnm.reinsurance_retrocession WHERE lien_flag = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceRetrocessionByLienFlag2: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceRetrocession
	for rows.Next() {
		var r ReinsuranceRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.ReinsuranceRef, &r.InsuredName, &r.NetAmount, &r.TreatyRef, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

