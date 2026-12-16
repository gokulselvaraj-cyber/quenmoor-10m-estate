# Baltic1Broker Rate

Every change to a baltic1broker rate is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic1broker rate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| broker ref | str | 12 |
| contact email | str | 80 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |
| cargo class | code | 4 |

Owner: Reinsurance team.
