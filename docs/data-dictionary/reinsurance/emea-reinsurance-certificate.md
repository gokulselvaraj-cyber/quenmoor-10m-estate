# Emea Reinsurance Certificate

Underwriting authority limits apply to the emea reinsurance certificate; amounts above the limit go to a referral queue.
Every change to a emea reinsurance certificate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| reinsurance ref | str | 10 |
| country code | code | 2 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |
| contact email | str | 80 |
| quantity | int | 9 |
| created by | str | 12 |
| line count | int | 5 |
| port of discharge | str | 5 |
| gross amount | dec | 15 |
| effective date | date | 8 |

Owner: Underwriting team.
