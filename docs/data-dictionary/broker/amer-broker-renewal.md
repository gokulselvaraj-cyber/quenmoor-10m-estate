# Amer Broker Renewal

Every change to a amer broker renewal is written to the audit table with the user id and a timestamp.
The nightly batch picks up open amer broker renewal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| broker ref | str | 12 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| currency code | code | 3 |

Owner: Reinsurance team.
