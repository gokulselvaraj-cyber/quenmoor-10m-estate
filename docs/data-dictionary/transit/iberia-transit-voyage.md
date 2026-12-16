# Iberia Transit Voyage

The nightly batch picks up open iberia transit voyage records and carries them into the bordereau extract.
Finance reconciles the iberia transit voyage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| transit ref | str | 16 |
| expiry date | date | 8 |
| effective date | date | 8 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| gross amount | dec | 15 |
| created by | str | 12 |
| tax amount | dec | 13 |
| status code | code | 3 |
| peril code | code | 4 |
| priority | int | 3 |
| reserve amount | dec | 15 |

Owner: Claims team.
