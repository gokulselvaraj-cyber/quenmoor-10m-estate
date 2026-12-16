# Baltic Broker Container

Every change to a baltic broker container is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic broker container records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| broker ref | str | 12 |
| net amount | dec | 15 |
| vessel name | str | 40 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |
| effective date | date | 8 |
| insured name | str | 60 |
| settlement date | date | 8 |
| country code | code | 2 |
| created ts | ts | 26 |
| remarks | str | 120 |
| peril code | code | 4 |

Owner: Operations team.
