<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-settlement-edit: marine settlement so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Marine Settlement" />
</jsp:include>
<div class="qnm-page qnm-marine-settlement">
  <h1>Marine Settlement</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Settlement no</th>
      <th>Marine ref</th>
      <th>Deductible amount</th>
      <th>Expiry date</th>
      <th>Contact email</th>
      <th>Created by</th>
      <th>Voyage ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${marineSettlementList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.settlementNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${marineSettlement.sumInsured gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-settlement.sum-insured.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineSettlement.voyageRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineSettlement.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineSettlement.marineRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineSettlement.marineRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineSettlement.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-settlement.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(marineSettlement.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:choose>
    <c:when test="${marineSettlement.cargoClass == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineSettlement.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineSettlement.marineRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-settlement.marine-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineSettlement.insuredName gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-settlement.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineSettlement.lineCount == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineSettlement.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineSettlement.createdBy == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineSettlement.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineSettlement.perilCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-settlement.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${marineSettlement.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-settlement.contact-email.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
