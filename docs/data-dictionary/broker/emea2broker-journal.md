# Emea2Broker Journal

Finance reconciles the emea2broker journal totals against the ledger at the end of each period.
Every change to a emea2broker journal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| broker ref | str | 16 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| insured name | str | 60 |
| container count | int | 5 |
| priority | int | 3 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| created by | str | 12 |
| tax amount | dec | 13 |
| settlement date | date | 8 |

Owner: Underwriting team.
