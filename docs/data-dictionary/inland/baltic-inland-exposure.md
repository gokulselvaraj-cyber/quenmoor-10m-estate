# Baltic Inland Exposure

Every change to a baltic inland exposure is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic inland exposure; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| inland ref | str | 10 |
| created by | str | 12 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| treaty ref | str | 12 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| effective date | date | 8 |

Owner: Claims team.
