# Emea1Marine Ledger

Finance reconciles the emea1marine ledger totals against the ledger at the end of each period.
The nightly batch picks up open emea1marine ledger records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| marine ref | str | 16 |
| port of loading | str | 5 |
| country code | code | 2 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| insured name | str | 60 |
| broker ref | str | 14 |
| vessel name | str | 40 |
| priority | int | 3 |

Owner: Claims team.
