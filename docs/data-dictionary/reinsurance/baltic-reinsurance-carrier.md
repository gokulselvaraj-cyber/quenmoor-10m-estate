# Baltic Reinsurance Carrier

Underwriting authority limits apply to the baltic reinsurance carrier; amounts above the limit go to a referral queue.
Every change to a baltic reinsurance carrier is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| reinsurance ref | str | 12 |
| insured name | str | 60 |
| effective date | date | 8 |
| port of loading | str | 5 |
| currency code | code | 3 |
| created by | str | 12 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| tax amount | dec | 13 |
| container count | int | 5 |

Owner: Claims team.
