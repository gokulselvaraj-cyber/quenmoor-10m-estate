# Amer Broker Referral

Finance reconciles the amer broker referral totals against the ledger at the end of each period.
The nightly batch picks up open amer broker referral records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| broker ref | str | 12 |
| expiry date | date | 8 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |
| country code | code | 2 |
| container count | int | 5 |
| vessel name | str | 40 |
| effective date | date | 8 |
| status code | code | 3 |

Owner: Operations team.
