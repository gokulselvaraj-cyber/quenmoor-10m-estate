      * ==================================================================
      * COPYBOOK : VOYH03Y0 - BALTIC HULL VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYH03Y0.
           05  VOYH-REC-TYPE        PIC X(2).
           05  VOYH-VOYAGE-NO             PIC X(12).
           05  VOYH-HULL-REF              PIC X(10).
           05  VOYH-UPDATED-TS            PIC X(26).
           05  VOYH-SURVEYOR-REF          PIC X(12).
           05  VOYH-PORT-OF-DISCHARGE     PIC X(5).
           05  VOYH-SETTLEMENT-DATE       PIC 9(8).
           05  VOYH-SETTLEMENT-DATE-R REDEFINES VOYH-SETTLEMENT-DATE.
               10  VOYH-YYYY  PIC 9(4).
               10  VOYH-MM    PIC 99.
               10  VOYH-DD    PIC 99.
           05  VOYH-PORT-OF-LOADING       PIC X(5).
           05  VOYH-PRIORITY              PIC S9(9) COMP.
           05  VOYH-CREATED-TS            PIC X(26).
           05  VOYH-STATUS-CODE           PIC X(3).
           05  VOYH-FILLER          PIC X(16).
