# Gulf1Offshore Hold

Underwriting authority limits apply to the gulf1offshore hold; amounts above the limit go to a referral queue.
Every change to a gulf1offshore hold is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| offshore ref | str | 12 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| currency code | code | 3 |
| effective date | date | 8 |
| container count | int | 5 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| remarks | str | 120 |

Owner: Finance team.
