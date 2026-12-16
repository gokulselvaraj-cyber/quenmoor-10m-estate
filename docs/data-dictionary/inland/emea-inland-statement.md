# Emea Inland Statement

Finance reconciles the emea inland statement totals against the ledger at the end of each period.
The nightly batch picks up open emea inland statement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| inland ref | str | 10 |
| peril code | code | 4 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |
| priority | int | 3 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |

Owner: Underwriting team.
