# Levant Cargo Exposure

Finance reconciles the levant cargo exposure totals against the ledger at the end of each period.
The nightly batch picks up open levant cargo exposure records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| cargo ref | str | 10 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| effective date | date | 8 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| priority | int | 3 |
| country code | code | 2 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| gross amount | dec | 15 |

Owner: Reinsurance team.
