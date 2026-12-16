# Apac Reinsurance Certificate

Every change to a apac reinsurance certificate is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the apac reinsurance certificate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| reinsurance ref | str | 12 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| country code | code | 2 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |

Owner: Operations team.
