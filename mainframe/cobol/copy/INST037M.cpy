      * ==================================================================
      * COPYBOOK : INST037M - IBERIA TRANSIT INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INST037M.
           05  INST-REC-TYPE        PIC X(2).
           05  INST-INSPECTION-NO         PIC X(12).
           05  INST-TRANSIT-REF           PIC X(16).
           05  INST-CURRENCY-CODE         PIC X(3).
           05  INST-CANCELLED-FLAG        PIC X.
           05  INST-EFFECTIVE-DATE        PIC 9(8).
           05  INST-EFFECTIVE-DATE-R REDEFINES INST-EFFECTIVE-DATE.
               10  INST-YYYY  PIC 9(4).
               10  INST-MM    PIC 99.
               10  INST-DD    PIC 99.
           05  INST-STATUS-CODE           PIC X(3).
           05  INST-SURVEYOR-REF          PIC X(12).
           05  INST-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INST-VOYAGE-REF            PIC X(16).
           05  INST-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INST-FILLER          PIC X(26).
