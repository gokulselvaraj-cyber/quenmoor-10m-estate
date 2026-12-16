# Iberia Transit Cession

Underwriting authority limits apply to the iberia transit cession; amounts above the limit go to a referral queue.
The nightly batch picks up open iberia transit cession records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| transit ref | str | 12 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| container count | int | 5 |
| peril code | code | 4 |
| created by | str | 12 |

Owner: Claims team.
