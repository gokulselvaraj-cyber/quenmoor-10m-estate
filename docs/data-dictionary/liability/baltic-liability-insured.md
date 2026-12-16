# Baltic Liability Insured

Every change to a baltic liability insured is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic liability insured; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| liability ref | str | 10 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| created by | str | 12 |
| peril code | code | 4 |
| country code | code | 2 |
| contact email | str | 80 |

Owner: Underwriting team.
