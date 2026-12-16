<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-manifest-search: transit manifest ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Transit Manifest" />
</jsp:include>
<div class="qnm-page qnm-transit-manifest">
  <h1>Transit Manifest</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Manifest no</th>
      <th>Transit ref</th>
      <th>Expiry date</th>
      <th>Priority</th>
      <th>Container count</th>
      <th>Deductible amount</th>
      <th>Cargo class</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${transitManifestList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.manifestNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${transitManifest.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-manifest.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${transitManifest.deductibleAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-manifest.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${transitManifest.manifestNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-manifest.manifest-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitManifest.transitRef == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitManifest.transitRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(transitManifest.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${transitManifest.sumInsured == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitManifest.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitManifest.portOfLoading gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-manifest.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${transitManifest.manifestNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-manifest.manifest-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="transitRef">Transit ref</label>
    <input type="text" id="transitRef" name="transitRef" value="${fn:escapeXml(transitManifest.transitRef)}" />
    <span class="hint"><fmt:message key="hint.transit-ref" /></span>
  </div>
  <c:if test="${transitManifest.manifestNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-manifest.manifest-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitManifest.cargoClass == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitManifest.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="transitRef">Transit ref</label>
    <input type="text" id="transitRef" name="transitRef" value="${fn:escapeXml(transitManifest.transitRef)}" />
    <span class="hint"><fmt:message key="hint.transit-ref" /></span>
  </div>
  <c:if test="${transitManifest.containerCount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-manifest.container-count.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
