# Baltic1Transit Slip

Every change to a baltic1transit slip is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic1transit slip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| transit ref | str | 16 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| contact email | str | 80 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| peril code | code | 4 |

Owner: Claims team.
