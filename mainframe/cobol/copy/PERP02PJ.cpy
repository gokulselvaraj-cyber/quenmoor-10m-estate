      * ==================================================================
      * COPYBOOK : PERP02PJ - NORDIC PROJECT PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERP02PJ.
           05  PERP-REC-TYPE        PIC X(2).
           05  PERP-PERIL-NO              PIC X(12).
           05  PERP-PROJECT-REF           PIC X(16).
           05  PERP-CANCELLED-FLAG        PIC X.
           05  PERP-BROKER-REF            PIC X(14).
           05  PERP-CURRENCY-CODE         PIC X(3).
           05  PERP-VOYAGE-REF            PIC X(16).
           05  PERP-TREATY-REF            PIC X(12).
           05  PERP-SURVEYOR-REF          PIC X(12).
           05  PERP-PERIL-CODE            PIC X(4).
           05  PERP-FILLER          PIC X(23).
