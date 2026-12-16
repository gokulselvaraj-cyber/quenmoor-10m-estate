# Nordic1Storage Payment

The nightly batch picks up open nordic1storage payment records and carries them into the bordereau extract.
Finance reconciles the nordic1storage payment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| storage ref | str | 12 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| country code | code | 2 |
| expiry date | date | 8 |

Owner: Underwriting team.
