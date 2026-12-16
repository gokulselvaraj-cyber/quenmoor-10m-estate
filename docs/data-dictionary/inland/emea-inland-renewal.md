# Emea Inland Renewal

Finance reconciles the emea inland renewal totals against the ledger at the end of each period.
The nightly batch picks up open emea inland renewal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| inland ref | str | 12 |
| tax amount | dec | 13 |
| created by | str | 12 |
| cancelled flag | bool | 1 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| sum insured | dec | 15 |

Owner: Reinsurance team.
