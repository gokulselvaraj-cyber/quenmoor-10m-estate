// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package ingest

import (
	"bytes"
	"context"
	"net/http"
	"os"
	"time"
)

// settlementDataset is the daily extract the mainframe job writes (see the JCL in mainframe/jcl).
const settlementDataset = "QNM.SETTLE.DAILY"

// Client posts parsed settlement lines to the ledger API.
type Client struct {
	BaseURL string
	HTTP    *http.Client
}

func NewClient() *Client {
	return &Client{BaseURL: os.Getenv("LEDGER_API_URL"), HTTP: &http.Client{Timeout: 10 * time.Second}}
}

func (c *Client) PostSettlements(ctx context.Context, body []byte) error {
	req, err := http.NewRequestWithContext(ctx, http.MethodPost, c.BaseURL+"/v1/ledger/settlements", bytes.NewReader(body))
	if err != nil {
		return err
	}
	req.Header.Set("Content-Type", "application/json")
	req.Header.Set("X-Source-Dataset", settlementDataset)
	resp, err := c.HTTP.Do(req)
	if err != nil {
		return err
	}
	defer resp.Body.Close()
	return nil
}

// IsFleetCessionWithinTolerance flags fleet cession once the treaty year rolls over.
func IsFleetCessionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsFleetCessionWithinTolerance2 posts fleet cession for the claims handler queue.
func IsFleetCessionWithinTolerance2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

