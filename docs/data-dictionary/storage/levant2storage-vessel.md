# Levant2Storage Vessel

The nightly batch picks up open levant2storage vessel records and carries them into the bordereau extract.
Every change to a levant2storage vessel is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| storage ref | str | 10 |
| currency code | code | 3 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| peril code | code | 4 |
| gross amount | dec | 15 |

Owner: Operations team.
