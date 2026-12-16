      * ==================================================================
      * COPYBOOK : ENDT017H - APAC TRANSIT ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDT017H.
           05  ENDT-REC-TYPE        PIC X(2).
           05  ENDT-ENDORSEMENT-NO        PIC X(12).
           05  ENDT-TRANSIT-REF           PIC X(16).
           05  ENDT-SURVEYOR-REF          PIC X(12).
           05  ENDT-LINE-COUNT            PIC S9(9) COMP.
           05  ENDT-REMARKS               PIC X(120).
           05  ENDT-LIEN-FLAG             PIC X.
           05  ENDT-STATUS-CODE           PIC X(3).
           05  ENDT-COUNTRY-CODE          PIC X(2).
           05  ENDT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDT-CANCELLED-FLAG        PIC X.
           05  ENDT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ENDT-FILLER          PIC X(21).
