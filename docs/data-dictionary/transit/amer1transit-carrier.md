# Amer1Transit Carrier

Every change to a amer1transit carrier is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer1transit carrier; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| transit ref | str | 12 |
| cargo class | code | 4 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| priority | int | 3 |
| container count | int | 5 |
| gross weight kg | dec | 11 |

Owner: Underwriting team.
