<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-settlement-list: marine settlement so finance can reconcile --%>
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
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(marineSettlement.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(marineSettlement.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${marineSettlement.marineRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-settlement.marine-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineSettlement.marineRef == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineSettlement.marineRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineSettlement.lineCount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-settlement.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="marineRef">Marine ref</label>
    <input type="text" id="marineRef" name="marineRef" value="${fn:escapeXml(marineSettlement.marineRef)}" />
    <span class="hint"><fmt:message key="hint.marine-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(marineSettlement.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="marineRef">Marine ref</label>
    <input type="text" id="marineRef" name="marineRef" value="${fn:escapeXml(marineSettlement.marineRef)}" />
    <span class="hint"><fmt:message key="hint.marine-ref" /></span>
  </div>
  <c:if test="${marineSettlement.deductibleAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-settlement.deductible-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(marineSettlement.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(marineSettlement.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(marineSettlement.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
