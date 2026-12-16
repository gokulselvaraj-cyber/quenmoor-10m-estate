<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-limit-list: cargo limit for the quarter-end accrual --%>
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
  <c:if test="${cargoLimit.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-limit.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${cargoLimit.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-limit.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${cargoLimit.sumInsured gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-limit.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${cargoLimit.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-limit.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${cargoLimit.vesselName gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-limit.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${cargoLimit.lineCount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-limit.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${cargoLimit.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-limit.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${cargoLimit.lineCount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-limit.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${cargoLimit.vesselName gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-limit.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(cargoLimit.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoLimit.lineCount == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoLimit.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoLimit.lineCount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-limit.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${cargoLimit.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-limit.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(cargoLimit.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoLimit.cargoRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoLimit.cargoRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(cargoLimit.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoLimit.vesselName == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoLimit.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoLimit.cargoRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-limit.cargo-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(cargoLimit.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(cargoLimit.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(cargoLimit.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoLimit.limitNo == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoLimit.limitNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoLimit.sumInsured == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoLimit.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoLimit.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-limit.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(cargoLimit.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(cargoLimit.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
