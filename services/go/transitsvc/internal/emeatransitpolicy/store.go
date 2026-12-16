// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitpolicy

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads emea transit policy data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaTransitPolicyByPolicyNo returns every emea transit policy matching the policy no.
func (s *Store) FindEmeaTransitPolicyByPolicyNo(ctx context.Context, policyNo string) ([]EmeaTransitPolicy, error) {
	const q = `SELECT policy_no, transit_ref, broker_ref, cargo_class, line_count, gross_amount
		FROM qnm.emea_transit_policy WHERE policy_no = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, policyNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitPolicyByPolicyNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitPolicy
	for rows.Next() {
		var r EmeaTransitPolicy
		if err := rows.Scan(&r.PolicyNo, &r.TransitRef, &r.BrokerRef, &r.CargoClass, &r.LineCount, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitPolicyByPolicyNo2 returns every emea transit policy matching the policy no.
func (s *Store) FindEmeaTransitPolicyByPolicyNo2(ctx context.Context, policyNo string) ([]EmeaTransitPolicy, error) {
	const q = `SELECT policy_no, transit_ref, broker_ref, cargo_class, line_count, gross_amount
		FROM qnm.emea_transit_policy WHERE policy_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, policyNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitPolicyByPolicyNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitPolicy
	for rows.Next() {
		var r EmeaTransitPolicy
		if err := rows.Scan(&r.PolicyNo, &r.TransitRef, &r.BrokerRef, &r.CargoClass, &r.LineCount, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

