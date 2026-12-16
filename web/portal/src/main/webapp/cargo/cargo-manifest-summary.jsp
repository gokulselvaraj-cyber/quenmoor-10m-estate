<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- cargo-manifest-summary: cargo manifest ahead of the audit cut-off --%>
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
  <c:choose>
    <c:when test="${cargoManifest.cargoRef == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoManifest.cargoRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${cargoManifest.containerCount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-manifest.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${cargoManifest.countryCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-manifest.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${cargoManifest.currencyCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-manifest.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${cargoManifest.currencyCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="cargo-manifest.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${cargoManifest.cargoRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="cargo-manifest.cargo-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${cargoManifest.containerCount == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoManifest.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoManifest.ratePct == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoManifest.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${cargoManifest.quantity == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${cargoManifest.quantity}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
