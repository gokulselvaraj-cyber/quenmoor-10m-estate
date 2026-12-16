# Storage Instalment

Every change to a storage instalment is written to the audit table with the user id and a timestamp.
Every change to a storage instalment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| storage ref | str | 16 |
| country code | code | 2 |
| port of discharge | str | 5 |
| insured name | str | 60 |
| reserve amount | dec | 15 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| remarks | str | 120 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| gross amount | dec | 15 |

Owner: Underwriting team.
