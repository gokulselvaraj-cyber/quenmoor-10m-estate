# Baltic Cargo Cession

Every change to a baltic cargo cession is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic cargo cession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| cargo ref | str | 10 |
| created by | str | 12 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| port of loading | str | 5 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |

Owner: Claims team.
