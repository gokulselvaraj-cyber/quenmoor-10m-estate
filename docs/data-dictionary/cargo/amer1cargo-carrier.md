# Amer1Cargo Carrier

Every change to a amer1cargo carrier is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer1cargo carrier; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| cargo ref | str | 10 |
| port of loading | str | 5 |
| broker ref | str | 14 |
| settlement date | date | 8 |
| created by | str | 12 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| contact email | str | 80 |

Owner: Reinsurance team.
