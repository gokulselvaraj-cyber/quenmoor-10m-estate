<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-binder-summary: marine binder before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Marine Binder" />
</jsp:include>
<div class="qnm-page qnm-marine-binder">
  <h1>Marine Binder</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Binder no</th>
      <th>Marine ref</th>
      <th>Country code</th>
      <th>Rate pct</th>
      <th>Broker ref</th>
      <th>Lien flag</th>
      <th>Expiry date</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${marineBinderList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.binderNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${marineBinder.vesselName gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-binder.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(marineBinder.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${marineBinder.netAmount == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineBinder.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineBinder.countryCode == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineBinder.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineBinder.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-binder.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${marineBinder.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-binder.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${marineBinder.marineRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-binder.marine-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="marineRef">Marine ref</label>
    <input type="text" id="marineRef" name="marineRef" value="${fn:escapeXml(marineBinder.marineRef)}" />
    <span class="hint"><fmt:message key="hint.marine-ref" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
