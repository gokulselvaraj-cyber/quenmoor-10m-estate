# Iberia1Offshore Surveyor

Underwriting authority limits apply to the iberia1offshore surveyor; amounts above the limit go to a referral queue.
Every change to a iberia1offshore surveyor is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| offshore ref | str | 16 |
| net amount | dec | 15 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| status code | code | 3 |
| line count | int | 5 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| port of discharge | str | 5 |

Owner: Underwriting team.
