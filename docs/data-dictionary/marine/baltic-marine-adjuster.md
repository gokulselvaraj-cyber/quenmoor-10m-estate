# Baltic Marine Adjuster

Finance reconciles the baltic marine adjuster totals against the ledger at the end of each period.
Underwriting authority limits apply to the baltic marine adjuster; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| marine ref | str | 16 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| container count | int | 5 |
| expiry date | date | 8 |
| priority | int | 3 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.
