<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-exclusion-summary: cargo exclusion ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Cargo Exclusion" />
</jsp:include>
<div class="qnm-page qnm-cargo-exclusion">
  <h1>Cargo Exclusion</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Exclusion no</th>
      <th>Cargo ref</th>
      <th>Net amount</th>
      <th>Created ts</th>
      <th>Peril code</th>
      <th>Container count</th>
      <th>Approved flag</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${cargoExclusionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.exclusionNo}" /></td>
          <td><c:out value="${row.cargoRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${cargoExclusion.cargoRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoExclusion.cargoRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoExclusion.exclusionNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-exclusion.exclusion-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoExclusion.ratePct == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoExclusion.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoExclusion.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-exclusion.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoExclusion.perilCode == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoExclusion.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoExclusion.perilCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-exclusion.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${cargoExclusion.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-exclusion.peril-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoExclusion.taxAmount == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoExclusion.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoExclusion.perilCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-exclusion.peril-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoExclusion.effectiveDate == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoExclusion.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoExclusion.containerCount == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoExclusion.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoExclusion.containerCount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-exclusion.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(cargoExclusion.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${cargoExclusion.containerCount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-exclusion.container-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoExclusion.taxAmount == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoExclusion.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(cargoExclusion.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:if test="${cargoExclusion.effectiveDate gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-exclusion.effective-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoExclusion.brokerRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoExclusion.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoExclusion.containerCount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="cargo-exclusion.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(cargoExclusion.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${cargoExclusion.containerCount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-exclusion.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(cargoExclusion.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${cargoExclusion.exclusionNo == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoExclusion.exclusionNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoExclusion.cargoRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-exclusion.cargo-ref.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
