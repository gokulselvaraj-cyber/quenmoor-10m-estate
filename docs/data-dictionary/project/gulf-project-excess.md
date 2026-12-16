# Gulf Project Excess

Every change to a gulf project excess is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the gulf project excess; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| project ref | str | 12 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| created by | str | 12 |
| broker ref | str | 14 |
| tax amount | dec | 13 |

Owner: Reinsurance team.
