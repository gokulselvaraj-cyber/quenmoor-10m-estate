# Emea1Transit Document

Every change to a emea1transit document is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea1transit document records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| transit ref | str | 16 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| contact email | str | 80 |
| remarks | str | 120 |
| country code | code | 2 |
| line count | int | 5 |
| approved flag | bool | 1 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
