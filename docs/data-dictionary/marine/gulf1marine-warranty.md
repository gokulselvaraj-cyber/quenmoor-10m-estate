# Gulf1Marine Warranty

Finance reconciles the gulf1marine warranty totals against the ledger at the end of each period.
The nightly batch picks up open gulf1marine warranty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| marine ref | str | 10 |
| treaty ref | str | 12 |
| line count | int | 5 |
| status code | code | 3 |
| sum insured | dec | 15 |
| broker ref | str | 14 |
| net amount | dec | 15 |
| priority | int | 3 |
| container count | int | 5 |
| effective date | date | 8 |
| remarks | str | 120 |

Owner: Underwriting team.
