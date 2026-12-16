# Iberia Marine Rate

The nightly batch picks up open iberia marine rate records and carries them into the bordereau extract.
Finance reconciles the iberia marine rate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| marine ref | str | 12 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| created by | str | 12 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| cargo class | code | 4 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| line count | int | 5 |
| effective date | date | 8 |

Owner: Claims team.
