# Levant2Offshore Vessel

Finance reconciles the levant2offshore vessel totals against the ledger at the end of each period.
Underwriting authority limits apply to the levant2offshore vessel; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| offshore ref | str | 16 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| created ts | ts | 26 |
| sum insured | dec | 15 |
| contact email | str | 80 |
| broker ref | str | 14 |
| created by | str | 12 |
| gross amount | dec | 15 |
| peril code | code | 4 |
| line count | int | 5 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.
