# Emea2Broker Statement

Finance reconciles the emea2broker statement totals against the ledger at the end of each period.
The nightly batch picks up open emea2broker statement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| broker ref | str | 12 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| priority | int | 3 |
| insured name | str | 60 |
| expiry date | date | 8 |
| tax amount | dec | 13 |
| port of loading | str | 5 |

Owner: Finance team.
