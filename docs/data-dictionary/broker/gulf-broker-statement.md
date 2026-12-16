# Gulf Broker Statement

Finance reconciles the gulf broker statement totals against the ledger at the end of each period.
The nightly batch picks up open gulf broker statement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| broker ref | str | 10 |
| vessel name | str | 40 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| contact email | str | 80 |
| effective date | date | 8 |
| lien flag | bool | 1 |
| line count | int | 5 |

Owner: Underwriting team.
