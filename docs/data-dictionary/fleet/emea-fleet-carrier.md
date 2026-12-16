# Emea Fleet Carrier

The nightly batch picks up open emea fleet carrier records and carries them into the bordereau extract.
Every change to a emea fleet carrier is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| fleet ref | str | 16 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| country code | code | 2 |
| cargo class | code | 4 |
| contact email | str | 80 |
| peril code | code | 4 |

Owner: Reinsurance team.
