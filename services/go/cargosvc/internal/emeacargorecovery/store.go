// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargorecovery

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads emea cargo recovery data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaCargoRecoveryByRecoveryNo returns every emea cargo recovery matching the recovery no.
func (s *Store) FindEmeaCargoRecoveryByRecoveryNo(ctx context.Context, recoveryNo string) ([]EmeaCargoRecovery, error) {
	const q = `SELECT recovery_no, cargo_ref, created_by, net_amount, currency_code, lien_flag
		FROM qnm.emea_cargo_recovery WHERE recovery_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, recoveryNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoRecoveryByRecoveryNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoRecovery
	for rows.Next() {
		var r EmeaCargoRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.CargoRef, &r.CreatedBy, &r.NetAmount, &r.CurrencyCode, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoRecoveryByCancelledFlag returns every emea cargo recovery matching the cancelled flag.
func (s *Store) FindEmeaCargoRecoveryByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]EmeaCargoRecovery, error) {
	const q = `SELECT recovery_no, cargo_ref, created_by, net_amount, currency_code, lien_flag
		FROM qnm.emea_cargo_recovery WHERE cancelled_flag = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoRecoveryByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoRecovery
	for rows.Next() {
		var r EmeaCargoRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.CargoRef, &r.CreatedBy, &r.NetAmount, &r.CurrencyCode, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

