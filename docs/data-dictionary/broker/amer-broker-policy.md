# Amer Broker Policy

The nightly batch picks up open amer broker policy records and carries them into the bordereau extract.
Every change to a amer broker policy is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| broker ref | str | 16 |
| reserve amount | dec | 15 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| expiry date | date | 8 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| effective date | date | 8 |
| created by | str | 12 |
| vessel name | str | 40 |

Owner: Operations team.
