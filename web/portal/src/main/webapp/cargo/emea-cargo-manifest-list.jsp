<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-cargo-manifest-list: emea cargo manifest for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Cargo Manifest" />
</jsp:include>
<div class="qnm-page qnm-emea-cargo-manifest">
  <h1>Emea Cargo Manifest</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Manifest no</th>
      <th>Cargo ref</th>
      <th>Created by</th>
      <th>Country code</th>
      <th>Effective date</th>
      <th>Cancelled flag</th>
      <th>Treaty ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaCargoManifestList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.manifestNo}" /></td>
          <td><c:out value="${row.cargoRef}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${emeaCargoManifest.deductibleAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-cargo-manifest.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoManifest.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-cargo-manifest.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoManifest.lineCount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-cargo-manifest.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="manifestNo">Manifest no</label>
    <input type="text" id="manifestNo" name="manifestNo" value="${fn:escapeXml(emeaCargoManifest.manifestNo)}" />
    <span class="hint"><fmt:message key="hint.manifest-no" /></span>
  </div>
  <c:if test="${emeaCargoManifest.cargoRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-cargo-manifest.cargo-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="manifestNo">Manifest no</label>
    <input type="text" id="manifestNo" name="manifestNo" value="${fn:escapeXml(emeaCargoManifest.manifestNo)}" />
    <span class="hint"><fmt:message key="hint.manifest-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(emeaCargoManifest.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${emeaCargoManifest.treatyRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-cargo-manifest.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoManifest.cancelledFlag gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-cargo-manifest.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoManifest.effectiveDate gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-cargo-manifest.effective-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaCargoManifest.lineCount == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaCargoManifest.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaCargoManifest.effectiveDate gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-cargo-manifest.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(emeaCargoManifest.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaCargoManifest.cancelledFlag == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaCargoManifest.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaCargoManifest.cargoRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-cargo-manifest.cargo-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoManifest.cargoRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-cargo-manifest.cargo-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoManifest.approvedFlag gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-cargo-manifest.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoManifest.countryCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-cargo-manifest.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaCargoManifest.approvedFlag == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaCargoManifest.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cargoRef">Cargo ref</label>
    <input type="text" id="cargoRef" name="cargoRef" value="${fn:escapeXml(emeaCargoManifest.cargoRef)}" />
    <span class="hint"><fmt:message key="hint.cargo-ref" /></span>
  </div>
  <c:if test="${emeaCargoManifest.deductibleAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-cargo-manifest.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoManifest.countryCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-cargo-manifest.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaCargoManifest.createdBy == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaCargoManifest.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaCargoManifest.deductibleAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-cargo-manifest.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoManifest.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-cargo-manifest.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(emeaCargoManifest.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(emeaCargoManifest.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${emeaCargoManifest.cancelledFlag gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-cargo-manifest.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoManifest.deductibleAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-cargo-manifest.deductible-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(emeaCargoManifest.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaCargoManifest.treatyRef == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaCargoManifest.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaCargoManifest.countryCode == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaCargoManifest.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaCargoManifest.effectiveDate gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-cargo-manifest.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoManifest.effectiveDate gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-cargo-manifest.effective-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaCargoManifest.lineCount == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaCargoManifest.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaCargoManifest.manifestNo == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaCargoManifest.manifestNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaCargoManifest.cargoRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-cargo-manifest.cargo-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoManifest.cargoRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-cargo-manifest.cargo-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaCargoManifest.cargoRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaCargoManifest.cargoRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
