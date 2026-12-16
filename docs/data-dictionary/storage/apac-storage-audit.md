# Apac Storage Audit

Every change to a apac storage audit is written to the audit table with the user id and a timestamp.
The nightly batch picks up open apac storage audit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| storage ref | str | 12 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |
| priority | int | 3 |
| broker ref | str | 14 |

Owner: Operations team.
