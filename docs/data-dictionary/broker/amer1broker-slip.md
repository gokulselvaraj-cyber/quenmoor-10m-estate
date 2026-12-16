# Amer1Broker Slip

Underwriting authority limits apply to the amer1broker slip; amounts above the limit go to a referral queue.
Underwriting authority limits apply to the amer1broker slip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| broker ref | str | 16 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| status code | code | 3 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |

Owner: Operations team.
