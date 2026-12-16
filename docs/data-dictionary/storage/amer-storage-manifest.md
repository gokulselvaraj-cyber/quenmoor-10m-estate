# Amer Storage Manifest

The nightly batch picks up open amer storage manifest records and carries them into the bordereau extract.
Every change to a amer storage manifest is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| storage ref | str | 12 |
| sum insured | dec | 15 |
| created by | str | 12 |
| currency code | code | 3 |
| effective date | date | 8 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| cargo class | code | 4 |

Owner: Operations team.
