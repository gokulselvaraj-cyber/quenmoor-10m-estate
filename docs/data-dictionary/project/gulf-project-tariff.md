# Gulf Project Tariff

Underwriting authority limits apply to the gulf project tariff; amounts above the limit go to a referral queue.
Every change to a gulf project tariff is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| project ref | str | 10 |
| treaty ref | str | 12 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |

Owner: Operations team.
