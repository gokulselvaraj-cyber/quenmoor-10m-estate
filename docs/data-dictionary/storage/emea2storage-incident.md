# Emea2Storage Incident

The nightly batch picks up open emea2storage incident records and carries them into the bordereau extract.
Every change to a emea2storage incident is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| storage ref | str | 10 |
| cancelled flag | bool | 1 |
| country code | code | 2 |
| approved flag | bool | 1 |
| created by | str | 12 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| contact email | str | 80 |

Owner: Operations team.
