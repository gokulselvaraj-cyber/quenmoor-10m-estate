# Levant Broker Document

The nightly batch picks up open levant broker document records and carries them into the bordereau extract.
Every change to a levant broker document is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| broker ref | str | 10 |
| vessel name | str | 40 |
| status code | code | 3 |
| lien flag | bool | 1 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| approved flag | bool | 1 |
| container count | int | 5 |
| currency code | code | 3 |
| remarks | str | 120 |

Owner: Reinsurance team.
