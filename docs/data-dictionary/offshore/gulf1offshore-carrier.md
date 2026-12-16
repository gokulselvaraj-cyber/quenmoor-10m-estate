# Gulf1Offshore Carrier

Underwriting authority limits apply to the gulf1offshore carrier; amounts above the limit go to a referral queue.
Every change to a gulf1offshore carrier is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| offshore ref | str | 16 |
| net amount | dec | 15 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| container count | int | 5 |
| approved flag | bool | 1 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| country code | code | 2 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |
| line count | int | 5 |

Owner: Underwriting team.
