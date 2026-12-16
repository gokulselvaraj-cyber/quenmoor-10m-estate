# Emea1Fleet Renewal

Every change to a emea1fleet renewal is written to the audit table with the user id and a timestamp.
Every change to a emea1fleet renewal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| fleet ref | str | 12 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| expiry date | date | 8 |
| approved flag | bool | 1 |
| remarks | str | 120 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| effective date | date | 8 |

Owner: Underwriting team.
