      * ==================================================================
      * COPYBOOK : DEDT01O7 - AMER TRANSIT DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDT01O7.
           05  DEDT-REC-TYPE        PIC X(2).
           05  DEDT-DEDUCTIBLE-NO         PIC X(12).
           05  DEDT-TRANSIT-REF           PIC X(10).
           05  DEDT-STATUS-CODE           PIC X(3).
           05  DEDT-TREATY-REF            PIC X(12).
           05  DEDT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEDT-VESSEL-NAME           PIC X(40).
           05  DEDT-UPDATED-TS            PIC X(26).
           05  DEDT-PRIORITY              PIC S9(9) COMP.
           05  DEDT-EFFECTIVE-DATE        PIC 9(8).
           05  DEDT-EFFECTIVE-DATE-R REDEFINES DEDT-EFFECTIVE-DATE.
               10  DEDT-YYYY  PIC 9(4).
               10  DEDT-MM    PIC 99.
               10  DEDT-DD    PIC 99.
           05  DEDT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEDT-FILLER          PIC X(23).
