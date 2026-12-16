<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-renewal-summary: cargo renewal for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Cargo Renewal" />
</jsp:include>
<div class="qnm-page qnm-cargo-renewal">
  <h1>Cargo Renewal</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Renewal no</th>
      <th>Cargo ref</th>
      <th>Surveyor ref</th>
      <th>Line count</th>
      <th>Gross amount</th>
      <th>Container count</th>
      <th>Cargo class</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${cargoRenewalList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.renewalNo}" /></td>
          <td><c:out value="${row.cargoRef}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(cargoRenewal.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(cargoRenewal.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${cargoRenewal.renewalNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-renewal.renewal-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoRenewal.cargoRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoRenewal.cargoRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoRenewal.grossAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-renewal.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${cargoRenewal.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-renewal.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoRenewal.ratePct == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoRenewal.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(cargoRenewal.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(cargoRenewal.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoRenewal.containerCount == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoRenewal.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoRenewal.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-renewal.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="renewalNo">Renewal no</label>
    <input type="text" id="renewalNo" name="renewalNo" value="${fn:escapeXml(cargoRenewal.renewalNo)}" />
    <span class="hint"><fmt:message key="hint.renewal-no" /></span>
  </div>
  <c:if test="${cargoRenewal.cargoClass gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-renewal.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${cargoRenewal.ratePct gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-renewal.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${cargoRenewal.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-renewal.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${cargoRenewal.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-renewal.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${cargoRenewal.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-renewal.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="renewalNo">Renewal no</label>
    <input type="text" id="renewalNo" name="renewalNo" value="${fn:escapeXml(cargoRenewal.renewalNo)}" />
    <span class="hint"><fmt:message key="hint.renewal-no" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoRenewal.surveyorRef == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoRenewal.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
