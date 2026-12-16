# Iberia Transit Limit

Underwriting authority limits apply to the iberia transit limit; amounts above the limit go to a referral queue.
Every change to a iberia transit limit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| transit ref | str | 12 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| created by | str | 12 |
| line count | int | 5 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| vessel name | str | 40 |
| net amount | dec | 15 |

Owner: Reinsurance team.
