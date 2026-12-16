<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-salvage-edit: transit salvage for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Transit Salvage" />
</jsp:include>
<div class="qnm-page qnm-transit-salvage">
  <h1>Transit Salvage</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Salvage no</th>
      <th>Transit ref</th>
      <th>Created ts</th>
      <th>Rate pct</th>
      <th>Deductible amount</th>
      <th>Treaty ref</th>
      <th>Effective date</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${transitSalvageList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.salvageNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(transitSalvage.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:if test="${transitSalvage.expiryDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-salvage.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${transitSalvage.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-salvage.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${transitSalvage.grossWeightKg gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-salvage.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${transitSalvage.containerCount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-salvage.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${transitSalvage.expiryDate gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-salvage.expiry-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(transitSalvage.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${transitSalvage.ratePct == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitSalvage.ratePct}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
