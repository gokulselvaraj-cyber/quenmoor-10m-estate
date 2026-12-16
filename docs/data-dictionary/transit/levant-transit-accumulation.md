# Levant Transit Accumulation

The nightly batch picks up open levant transit accumulation records and carries them into the bordereau extract.
The nightly batch picks up open levant transit accumulation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| transit ref | str | 16 |
| status code | code | 3 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |
| country code | code | 2 |

Owner: Reinsurance team.
