# Baltic Transit Settlement

Every change to a baltic transit settlement is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic transit settlement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| transit ref | str | 12 |
| broker ref | str | 14 |
| effective date | date | 8 |
| priority | int | 3 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |
| country code | code | 2 |
| treaty ref | str | 12 |

Owner: Claims team.
