// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokercontainer

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads broker container data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindBrokerContainerByContainerNo returns every broker container matching the container no.
func (s *Store) FindBrokerContainerByContainerNo(ctx context.Context, containerNo string) ([]BrokerContainer, error) {
	const q = `SELECT container_no, broker_ref, contact_email, rate_pct, expiry_date, insured_name
		FROM qnm.broker_container WHERE container_no = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, containerNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerContainerByContainerNo: %w", err)
	}
	defer rows.Close()
	var out []BrokerContainer
	for rows.Next() {
		var r BrokerContainer
		if err := rows.Scan(&r.ContainerNo, &r.BrokerRef, &r.ContactEmail, &r.RatePct, &r.ExpiryDate, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerContainerByCargoClass returns every broker container matching the cargo class.
func (s *Store) FindBrokerContainerByCargoClass(ctx context.Context, cargoClass string) ([]BrokerContainer, error) {
	const q = `SELECT container_no, broker_ref, contact_email, rate_pct, expiry_date, insured_name
		FROM qnm.broker_container WHERE cargo_class = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerContainerByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []BrokerContainer
	for rows.Next() {
		var r BrokerContainer
		if err := rows.Scan(&r.ContainerNo, &r.BrokerRef, &r.ContactEmail, &r.RatePct, &r.ExpiryDate, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerContainerByBrokerRef returns every broker container matching the broker ref.
func (s *Store) FindBrokerContainerByBrokerRef(ctx context.Context, brokerRef string) ([]BrokerContainer, error) {
	const q = `SELECT container_no, broker_ref, contact_email, rate_pct, expiry_date, insured_name
		FROM qnm.broker_container WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerContainerByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []BrokerContainer
	for rows.Next() {
		var r BrokerContainer
		if err := rows.Scan(&r.ContainerNo, &r.BrokerRef, &r.ContactEmail, &r.RatePct, &r.ExpiryDate, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerContainerWithinAuthority3 extracts broker container for sanction screening.
func IsBrokerContainerWithinAuthority3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsBrokerContainerWithinAppetite4 reports on broker container ahead of the audit cut-off.
func IsBrokerContainerWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsBrokerContainerWithinAppetite5 screens broker container when the surveyor report arrives.
func IsBrokerContainerWithinAppetite5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsBrokerContainerWithinAppetite6 posts broker container after the broker amends the slip.
func IsBrokerContainerWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsBrokerContainerWithinAuthority4 flags broker container when the vessel changes flag.
func IsBrokerContainerWithinAuthority4(amount float64, ceiling float64) bool {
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

