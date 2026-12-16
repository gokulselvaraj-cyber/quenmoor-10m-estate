<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-exposure-list: cargo exposure before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Cargo Exposure" />
</jsp:include>
<div class="qnm-page qnm-cargo-exposure">
  <h1>Cargo Exposure</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Exposure no</th>
      <th>Cargo ref</th>
      <th>Contact email</th>
      <th>Peril code</th>
      <th>Settlement date</th>
      <th>Sum insured</th>
      <th>Net amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${cargoExposureList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.exposureNo}" /></td>
          <td><c:out value="${row.cargoRef}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${cargoExposure.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-exposure.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${cargoExposure.exposureNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-exposure.exposure-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(cargoExposure.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(cargoExposure.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoExposure.contactEmail == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoExposure.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(cargoExposure.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(cargoExposure.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:if test="${cargoExposure.sumInsured gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-exposure.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${cargoExposure.perilCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-exposure.peril-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoExposure.expiryDate == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoExposure.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(cargoExposure.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${cargoExposure.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-exposure.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${cargoExposure.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-exposure.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(cargoExposure.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:if test="${cargoExposure.exposureNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-exposure.exposure-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(cargoExposure.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:if test="${cargoExposure.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-exposure.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${cargoExposure.netAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-exposure.net-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(cargoExposure.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(cargoExposure.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(cargoExposure.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(cargoExposure.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="cargoRef">Cargo ref</label>
    <input type="text" id="cargoRef" name="cargoRef" value="${fn:escapeXml(cargoExposure.cargoRef)}" />
    <span class="hint"><fmt:message key="hint.cargo-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoExposure.ratePct == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoExposure.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(cargoExposure.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(cargoExposure.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:if test="${cargoExposure.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-exposure.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${cargoExposure.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-exposure.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${cargoExposure.netAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-exposure.net-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(cargoExposure.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${cargoExposure.remarks gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-exposure.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${cargoExposure.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-exposure.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(cargoExposure.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <div class="qnm-field">
    <label for="exposureNo">Exposure no</label>
    <input type="text" id="exposureNo" name="exposureNo" value="${fn:escapeXml(cargoExposure.exposureNo)}" />
    <span class="hint"><fmt:message key="hint.exposure-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(cargoExposure.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoExposure.remarks == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoExposure.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoExposure.settlementDate == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoExposure.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoExposure.sumInsured == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoExposure.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(cargoExposure.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
