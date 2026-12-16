      * ==================================================================
      * COPYBOOK : QUOF035E - IBERIA FLEET QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOF035E.
           05  QUOF-REC-TYPE        PIC X(2).
           05  QUOF-QUOTE-NO              PIC X(12).
           05  QUOF-FLEET-REF             PIC X(12).
           05  QUOF-VOYAGE-REF            PIC X(16).
           05  QUOF-BROKER-REF            PIC X(14).
           05  QUOF-PRIORITY              PIC S9(9) COMP.
           05  QUOF-CURRENCY-CODE         PIC X(3).
           05  QUOF-VESSEL-NAME           PIC X(40).
           05  QUOF-REMARKS               PIC X(120).
           05  QUOF-SURVEYOR-REF          PIC X(12).
           05  QUOF-PERIL-CODE            PIC X(4).
           05  QUOF-EFFECTIVE-DATE        PIC 9(8).
           05  QUOF-EFFECTIVE-DATE-R REDEFINES QUOF-EFFECTIVE-DATE.
               10  QUOF-YYYY  PIC 9(4).
               10  QUOF-MM    PIC 99.
               10  QUOF-DD    PIC 99.
           05  QUOF-LINE-COUNT            PIC S9(9) COMP.
           05  QUOF-FILLER          PIC X(18).
