// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshorecontainer

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads offshore container data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindOffshoreContainerByContainerNo returns every offshore container matching the container no.
func (s *Store) FindOffshoreContainerByContainerNo(ctx context.Context, containerNo string) ([]OffshoreContainer, error) {
	const q = `SELECT container_no, offshore_ref, reserve_amount, status_code, remarks, lien_flag
		FROM qnm.offshore_container WHERE container_no = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, containerNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreContainerByContainerNo: %w", err)
	}
	defer rows.Close()
	var out []OffshoreContainer
	for rows.Next() {
		var r OffshoreContainer
		if err := rows.Scan(&r.ContainerNo, &r.OffshoreRef, &r.ReserveAmount, &r.StatusCode, &r.Remarks, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreContainerWithinTolerance4 recalculates offshore container for the monthly bordereau.
func IsOffshoreContainerWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsOffshoreContainerWithinTolerance5 validates offshore container when the surveyor report arrives.
func IsOffshoreContainerWithinTolerance5(amount float64, ceiling float64) bool {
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

