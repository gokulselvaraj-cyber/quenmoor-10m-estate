# Emea2Project Exclusion

Underwriting authority limits apply to the emea2project exclusion; amounts above the limit go to a referral queue.
Every change to a emea2project exclusion is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| project ref | str | 12 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| status code | code | 3 |
| effective date | date | 8 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| expiry date | date | 8 |

Owner: Finance team.
