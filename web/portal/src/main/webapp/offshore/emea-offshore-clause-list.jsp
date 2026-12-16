<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-offshore-clause-list: emea offshore clause when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Offshore Clause" />
</jsp:include>
<div class="qnm-page qnm-emea-offshore-clause">
  <h1>Emea Offshore Clause</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Clause no</th>
      <th>Offshore ref</th>
      <th>Surveyor ref</th>
      <th>Remarks</th>
      <th>Status code</th>
      <th>Reserve amount</th>
      <th>Expiry date</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaOffshoreClauseList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.clauseNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${emeaOffshoreClause.surveyorRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-offshore-clause.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaOffshoreClause.portOfDischarge == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreClause.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaOffshoreClause.sumInsured gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-offshore-clause.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${emeaOffshoreClause.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-offshore-clause.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${emeaOffshoreClause.portOfDischarge gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-offshore-clause.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaOffshoreClause.remarks == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreClause.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaOffshoreClause.clauseNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-offshore-clause.clause-no.notice" />
    </div>
  </c:if>
  <c:if test="${emeaOffshoreClause.sumInsured gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-offshore-clause.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${emeaOffshoreClause.offshoreRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-offshore-clause.offshore-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaOffshoreClause.clauseNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-offshore-clause.clause-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="offshoreRef">Offshore ref</label>
    <input type="text" id="offshoreRef" name="offshoreRef" value="${fn:escapeXml(emeaOffshoreClause.offshoreRef)}" />
    <span class="hint"><fmt:message key="hint.offshore-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaOffshoreClause.createdTs == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreClause.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaOffshoreClause.portOfDischarge gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-offshore-clause.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaOffshoreClause.statusCode == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaOffshoreClause.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(emeaOffshoreClause.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(emeaOffshoreClause.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
