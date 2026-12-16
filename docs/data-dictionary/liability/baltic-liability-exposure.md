# Baltic Liability Exposure

Underwriting authority limits apply to the baltic liability exposure; amounts above the limit go to a referral queue.
Every change to a baltic liability exposure is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| liability ref | str | 16 |
| expiry date | date | 8 |
| created by | str | 12 |
| priority | int | 3 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| line count | int | 5 |
| container count | int | 5 |

Owner: Underwriting team.
