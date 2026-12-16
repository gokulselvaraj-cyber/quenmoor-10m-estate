# Baltic1Broker Peril

Every change to a baltic1broker peril is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic1broker peril; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| broker ref | str | 16 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |
| country code | code | 2 |
| treaty ref | str | 12 |
| created by | str | 12 |

Owner: Operations team.
