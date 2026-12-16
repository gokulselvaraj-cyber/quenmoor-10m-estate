# Levant Fleet Carrier

Every change to a levant fleet carrier is written to the audit table with the user id and a timestamp.
The nightly batch picks up open levant fleet carrier records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| fleet ref | str | 16 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| line count | int | 5 |
| created by | str | 12 |
| gross weight kg | dec | 11 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| priority | int | 3 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| net amount | dec | 15 |
| created ts | ts | 26 |

Owner: Operations team.
