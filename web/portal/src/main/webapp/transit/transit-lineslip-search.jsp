<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-lineslip-search: transit lineslip when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Transit Lineslip" />
</jsp:include>
<div class="qnm-page qnm-transit-lineslip">
  <h1>Transit Lineslip</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Lineslip no</th>
      <th>Transit ref</th>
      <th>Settlement date</th>
      <th>Effective date</th>
      <th>Rate pct</th>
      <th>Cargo class</th>
      <th>Port of loading</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${transitLineslipList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.lineslipNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${transitLineslip.cargoClass gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-lineslip.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${transitLineslip.currencyCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-lineslip.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${transitLineslip.transitRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-lineslip.transit-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitLineslip.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-lineslip.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${transitLineslip.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-lineslip.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(transitLineslip.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <div class="qnm-field">
    <label for="lineslipNo">Lineslip no</label>
    <input type="text" id="lineslipNo" name="lineslipNo" value="${fn:escapeXml(transitLineslip.lineslipNo)}" />
    <span class="hint"><fmt:message key="hint.lineslip-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(transitLineslip.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(transitLineslip.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${transitLineslip.transitRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-lineslip.transit-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(transitLineslip.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:choose>
    <c:when test="${transitLineslip.settlementDate == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitLineslip.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitLineslip.currencyCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-lineslip.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${transitLineslip.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-lineslip.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(transitLineslip.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(transitLineslip.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:choose>
    <c:when test="${transitLineslip.portOfLoading == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitLineslip.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitLineslip.lineslipNo == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitLineslip.lineslipNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(transitLineslip.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(transitLineslip.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${transitLineslip.priority gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-lineslip.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lineslipNo">Lineslip no</label>
    <input type="text" id="lineslipNo" name="lineslipNo" value="${fn:escapeXml(transitLineslip.lineslipNo)}" />
    <span class="hint"><fmt:message key="hint.lineslip-no" /></span>
  </div>
  <c:if test="${transitLineslip.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-lineslip.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitLineslip.cargoClass == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitLineslip.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lineslipNo">Lineslip no</label>
    <input type="text" id="lineslipNo" name="lineslipNo" value="${fn:escapeXml(transitLineslip.lineslipNo)}" />
    <span class="hint"><fmt:message key="hint.lineslip-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="transitRef">Transit ref</label>
    <input type="text" id="transitRef" name="transitRef" value="${fn:escapeXml(transitLineslip.transitRef)}" />
    <span class="hint"><fmt:message key="hint.transit-ref" /></span>
  </div>
  <c:if test="${transitLineslip.effectiveDate gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-lineslip.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="transitRef">Transit ref</label>
    <input type="text" id="transitRef" name="transitRef" value="${fn:escapeXml(transitLineslip.transitRef)}" />
    <span class="hint"><fmt:message key="hint.transit-ref" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
