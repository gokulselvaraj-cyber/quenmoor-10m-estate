<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-limit-edit: cargo limit for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Cargo Limit" />
</jsp:include>
<div class="qnm-page qnm-cargo-limit">
  <h1>Cargo Limit</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Limit no</th>
      <th>Cargo ref</th>
      <th>Country code</th>
      <th>Insured name</th>
      <th>Line count</th>
      <th>Tax amount</th>
      <th>Cancelled flag</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${cargoLimitList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.limitNo}" /></td>
          <td><c:out value="${row.cargoRef}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${cargoLimit.cancelledFlag gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-limit.cancelled-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(cargoLimit.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="cargoRef">Cargo ref</label>
    <input type="text" id="cargoRef" name="cargoRef" value="${fn:escapeXml(cargoLimit.cargoRef)}" />
    <span class="hint"><fmt:message key="hint.cargo-ref" /></span>
  </div>
  <c:if test="${cargoLimit.sumInsured gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-limit.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${cargoLimit.lineCount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-limit.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${cargoLimit.insuredName gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-limit.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${cargoLimit.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-limit.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${cargoLimit.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-limit.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoRef">Cargo ref</label>
    <input type="text" id="cargoRef" name="cargoRef" value="${fn:escapeXml(cargoLimit.cargoRef)}" />
    <span class="hint"><fmt:message key="hint.cargo-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoLimit.sumInsured == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoLimit.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoLimit.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-limit.status-code.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
