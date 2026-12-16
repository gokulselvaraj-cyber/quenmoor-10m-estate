      * ==================================================================
      * COPYBOOK : HOLI03JN - GULF INLAND HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLI03JN.
           05  HOLI-REC-TYPE        PIC X(2).
           05  HOLI-HOLD-NO               PIC X(12).
           05  HOLI-INLAND-REF            PIC X(10).
           05  HOLI-REMARKS               PIC X(120).
           05  HOLI-STATUS-CODE           PIC X(3).
           05  HOLI-SURVEYOR-REF          PIC X(12).
           05  HOLI-VOYAGE-REF            PIC X(16).
           05  HOLI-CARGO-CLASS           PIC X(4).
           05  HOLI-CONTACT-EMAIL         PIC X(80).
           05  HOLI-BROKER-REF            PIC X(14).
           05  HOLI-FILLER          PIC X(27).
