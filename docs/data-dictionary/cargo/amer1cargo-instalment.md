# Amer1Cargo Instalment

Every change to a amer1cargo instalment is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer1cargo instalment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| cargo ref | str | 16 |
| sum insured | dec | 15 |
| contact email | str | 80 |
| line count | int | 5 |
| remarks | str | 120 |
| currency code | code | 3 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |
| broker ref | str | 14 |

Owner: Reinsurance team.
