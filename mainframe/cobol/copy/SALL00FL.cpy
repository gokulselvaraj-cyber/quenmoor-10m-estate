      * ==================================================================
      * COPYBOOK : SALL00FL - LIABILITY SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALL00FL.
           05  SALL-REC-TYPE        PIC X(2).
           05  SALL-SALVAGE-NO            PIC X(12).
           05  SALL-LIABILITY-REF         PIC X(12).
           05  SALL-PRIORITY              PIC S9(9) COMP.
           05  SALL-VESSEL-NAME           PIC X(40).
           05  SALL-CURRENCY-CODE         PIC X(3).
           05  SALL-VOYAGE-REF            PIC X(16).
           05  SALL-PORT-OF-DISCHARGE     PIC X(5).
           05  SALL-SURVEYOR-REF          PIC X(12).
           05  SALL-EFFECTIVE-DATE        PIC 9(8).
           05  SALL-EFFECTIVE-DATE-R REDEFINES SALL-EFFECTIVE-DATE.
               10  SALL-YYYY  PIC 9(4).
               10  SALL-MM    PIC 99.
               10  SALL-DD    PIC 99.
           05  SALL-TREATY-REF            PIC X(12).
           05  SALL-FILLER          PIC X(25).
