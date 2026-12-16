<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-manifest-edit: cargo manifest for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Cargo Manifest" />
</jsp:include>
<div class="qnm-page qnm-cargo-manifest">
  <h1>Cargo Manifest</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Manifest no</th>
      <th>Cargo ref</th>
      <th>Container count</th>
      <th>Country code</th>
      <th>Quantity</th>
      <th>Gross amount</th>
      <th>Created by</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${cargoManifestList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.manifestNo}" /></td>
          <td><c:out value="${row.cargoRef}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.createdBy}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(cargoManifest.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${cargoManifest.treatyRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-manifest.treaty-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoManifest.ratePct == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoManifest.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoManifest.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-manifest.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoManifest.manifestNo == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoManifest.manifestNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoManifest.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-manifest.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(cargoManifest.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoManifest.containerCount == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoManifest.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(cargoManifest.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoManifest.createdBy == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoManifest.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(cargoManifest.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${cargoManifest.treatyRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-manifest.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${cargoManifest.lineCount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-manifest.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${cargoManifest.cargoRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-manifest.cargo-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoManifest.createdBy == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoManifest.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoManifest.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-manifest.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${cargoManifest.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-manifest.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(cargoManifest.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${cargoManifest.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-manifest.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${cargoManifest.countryCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-manifest.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${cargoManifest.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-manifest.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoManifest.createdBy == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoManifest.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoManifest.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-manifest.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${cargoManifest.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-manifest.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoManifest.effectiveDate == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoManifest.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(cargoManifest.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(cargoManifest.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(cargoManifest.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(cargoManifest.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoManifest.lineCount == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoManifest.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoManifest.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-manifest.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${cargoManifest.grossWeightKg gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-manifest.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${cargoManifest.manifestNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-manifest.manifest-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(cargoManifest.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoManifest.createdBy == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoManifest.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(cargoManifest.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(cargoManifest.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoManifest.grossWeightKg == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoManifest.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
