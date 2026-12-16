      * ==================================================================
      * COPYBOOK : VESC012P - EMEA CARGO VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESC012P.
           05  VESC-REC-TYPE        PIC X(2).
           05  VESC-VESSEL-NO             PIC X(12).
           05  VESC-CARGO-REF             PIC X(12).
           05  VESC-TREATY-REF            PIC X(12).
           05  VESC-UPDATED-TS            PIC X(26).
           05  VESC-PRIORITY              PIC S9(9) COMP.
           05  VESC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VESC-STATUS-CODE           PIC X(3).
           05  VESC-CREATED-TS            PIC X(26).
           05  VESC-CURRENCY-CODE         PIC X(3).
           05  VESC-FILLER          PIC X(17).
