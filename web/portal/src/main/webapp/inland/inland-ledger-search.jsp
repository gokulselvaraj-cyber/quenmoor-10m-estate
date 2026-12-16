<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-ledger-search: inland ledger for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Inland Ledger" />
</jsp:include>
<div class="qnm-page qnm-inland-ledger">
  <h1>Inland Ledger</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Ledger no</th>
      <th>Inland ref</th>
      <th>Country code</th>
      <th>Vessel name</th>
      <th>Cancelled flag</th>
      <th>Voyage ref</th>
      <th>Insured name</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${inlandLedgerList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.ledgerNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${inlandLedger.approvedFlag gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-ledger.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${inlandLedger.updatedTs gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-ledger.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${inlandLedger.quantity gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-ledger.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandLedger.ledgerNo == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandLedger.ledgerNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandLedger.cancelledFlag gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-ledger.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${inlandLedger.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-ledger.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${inlandLedger.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-ledger.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandLedger.perilCode == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandLedger.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandLedger.countryCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-ledger.country-code.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
