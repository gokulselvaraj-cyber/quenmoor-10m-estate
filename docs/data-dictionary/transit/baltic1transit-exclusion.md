# Baltic1Transit Exclusion

Every change to a baltic1transit exclusion is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic1transit exclusion; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| transit ref | str | 12 |
| vessel name | str | 40 |
| effective date | date | 8 |
| line count | int | 5 |
| expiry date | date | 8 |
| priority | int | 3 |
| currency code | code | 3 |
| peril code | code | 4 |

Owner: Operations team.
