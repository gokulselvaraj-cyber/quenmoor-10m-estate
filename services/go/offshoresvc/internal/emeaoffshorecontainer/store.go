// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshorecontainer

import (
	"context"
	"database/sql"
	"fmt"
	"time"
)

// Store reads emea offshore container data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaOffshoreContainerByContainerNo returns every emea offshore container matching the container no.
func (s *Store) FindEmeaOffshoreContainerByContainerNo(ctx context.Context, containerNo string) ([]EmeaOffshoreContainer, error) {
	const q = `SELECT container_no, offshore_ref, lien_flag, settlement_date, contact_email, rate_pct
		FROM qnm.emea_offshore_container WHERE container_no = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, containerNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreContainerByContainerNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreContainer
	for rows.Next() {
		var r EmeaOffshoreContainer
		if err := rows.Scan(&r.ContainerNo, &r.OffshoreRef, &r.LienFlag, &r.SettlementDate, &r.ContactEmail, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreContainerByUpdatedTs returns every emea offshore container matching the updated ts.
func (s *Store) FindEmeaOffshoreContainerByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]EmeaOffshoreContainer, error) {
	const q = `SELECT container_no, offshore_ref, lien_flag, settlement_date, contact_email, rate_pct
		FROM qnm.emea_offshore_container WHERE updated_ts = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreContainerByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreContainer
	for rows.Next() {
		var r EmeaOffshoreContainer
		if err := rows.Scan(&r.ContainerNo, &r.OffshoreRef, &r.LienFlag, &r.SettlementDate, &r.ContactEmail, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

