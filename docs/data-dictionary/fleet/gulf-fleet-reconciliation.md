# Gulf Fleet Reconciliation

The nightly batch picks up open gulf fleet reconciliation records and carries them into the bordereau extract.
Finance reconciles the gulf fleet reconciliation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| fleet ref | str | 12 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| lien flag | bool | 1 |
| priority | int | 3 |
| updated ts | ts | 26 |
| broker ref | str | 14 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.
