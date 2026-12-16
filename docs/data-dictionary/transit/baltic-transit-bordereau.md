# Baltic Transit Bordereau

The nightly batch picks up open baltic transit bordereau records and carries them into the bordereau extract.
Underwriting authority limits apply to the baltic transit bordereau; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| transit ref | str | 16 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| created ts | ts | 26 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| line count | int | 5 |
| rate pct | dec | 7 |

Owner: Claims team.
