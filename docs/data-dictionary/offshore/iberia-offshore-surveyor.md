# Iberia Offshore Surveyor

Underwriting authority limits apply to the iberia offshore surveyor; amounts above the limit go to a referral queue.
Every change to a iberia offshore surveyor is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| offshore ref | str | 10 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |
| country code | code | 2 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| port of loading | str | 5 |
| priority | int | 3 |

Owner: Claims team.
