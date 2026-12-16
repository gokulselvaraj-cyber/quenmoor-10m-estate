# Baltic1Transit Limit

The nightly batch picks up open baltic1transit limit records and carries them into the bordereau extract.
Every change to a baltic1transit limit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| transit ref | str | 16 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| country code | code | 2 |
| effective date | date | 8 |

Owner: Underwriting team.
