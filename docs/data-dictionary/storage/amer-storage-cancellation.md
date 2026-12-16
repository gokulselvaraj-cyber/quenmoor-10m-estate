# Amer Storage Cancellation

The nightly batch picks up open amer storage cancellation records and carries them into the bordereau extract.
Every change to a amer storage cancellation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| storage ref | str | 16 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |
| container count | int | 5 |
| remarks | str | 120 |
| effective date | date | 8 |
| vessel name | str | 40 |
| peril code | code | 4 |
| priority | int | 3 |
| deductible amount | dec | 15 |

Owner: Underwriting team.
