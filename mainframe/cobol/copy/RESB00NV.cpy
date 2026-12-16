      * ==================================================================
      * COPYBOOK : RESB00NV - EMEA BROKER RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESB00NV.
           05  RESB-REC-TYPE        PIC X(2).
           05  RESB-RESERVE-NO            PIC X(12).
           05  RESB-BROKER-REF            PIC X(12).
           05  RESB-SURVEYOR-REF          PIC X(12).
           05  RESB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RESB-TREATY-REF            PIC X(12).
           05  RESB-COUNTRY-CODE          PIC X(2).
           05  RESB-PRIORITY              PIC S9(9) COMP.
           05  RESB-UPDATED-TS            PIC X(26).
           05  RESB-STATUS-CODE           PIC X(3).
           05  RESB-PERIL-CODE            PIC X(4).
           05  RESB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RESB-FILLER          PIC X(35).
