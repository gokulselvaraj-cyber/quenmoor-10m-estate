# Marine Renewal

Finance reconciles the marine renewal totals against the ledger at the end of each period.
The nightly batch picks up open marine renewal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| marine ref | str | 16 |
| created ts | ts | 26 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
