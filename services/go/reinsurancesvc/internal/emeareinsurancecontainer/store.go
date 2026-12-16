// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancecontainer

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea reinsurance container data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaReinsuranceContainerByContainerNo returns every emea reinsurance container matching the container no.
func (s *Store) FindEmeaReinsuranceContainerByContainerNo(ctx context.Context, containerNo string) ([]EmeaReinsuranceContainer, error) {
	const q = `SELECT container_no, reinsurance_ref, updated_ts, broker_ref, net_amount, treaty_ref
		FROM qnm.emea_reinsurance_container WHERE container_no = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, containerNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceContainerByContainerNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceContainer
	for rows.Next() {
		var r EmeaReinsuranceContainer
		if err := rows.Scan(&r.ContainerNo, &r.ReinsuranceRef, &r.UpdatedTs, &r.BrokerRef, &r.NetAmount, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceContainerByExpiryDate returns every emea reinsurance container matching the expiry date.
func (s *Store) FindEmeaReinsuranceContainerByExpiryDate(ctx context.Context, expiryDate time.Time) ([]EmeaReinsuranceContainer, error) {
	const q = `SELECT container_no, reinsurance_ref, updated_ts, broker_ref, net_amount, treaty_ref
		FROM qnm.emea_reinsurance_container WHERE expiry_date = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceContainerByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceContainer
	for rows.Next() {
		var r EmeaReinsuranceContainer
		if err := rows.Scan(&r.ContainerNo, &r.ReinsuranceRef, &r.UpdatedTs, &r.BrokerRef, &r.NetAmount, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceContainerWithinAuthority3 reverses emea reinsurance container once the treaty year rolls over.
func IsEmeaReinsuranceContainerWithinAuthority3(amount float64, ceiling float64) bool {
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

