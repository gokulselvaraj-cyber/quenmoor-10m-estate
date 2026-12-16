# Baltic Reinsurance Adjuster

Every change to a baltic reinsurance adjuster is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic reinsurance adjuster; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| reinsurance ref | str | 12 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| created by | str | 12 |
| contact email | str | 80 |
| peril code | code | 4 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| voyage ref | str | 16 |

Owner: Reinsurance team.
