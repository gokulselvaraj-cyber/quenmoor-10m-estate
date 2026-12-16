<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-manifest-detail: inland manifest ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Inland Manifest" />
</jsp:include>
<div class="qnm-page qnm-inland-manifest">
  <h1>Inland Manifest</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Manifest no</th>
      <th>Inland ref</th>
      <th>Status code</th>
      <th>Port of loading</th>
      <th>Net amount</th>
      <th>Currency code</th>
      <th>Container count</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${inlandManifestList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.manifestNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${inlandManifest.reserveAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-manifest.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${inlandManifest.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-manifest.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${inlandManifest.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-manifest.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${inlandManifest.containerCount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-manifest.container-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandManifest.cargoClass == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandManifest.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandManifest.portOfLoading gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-manifest.port-of-loading.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(inlandManifest.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:if test="${inlandManifest.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-manifest.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${inlandManifest.manifestNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-manifest.manifest-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="manifestNo">Manifest no</label>
    <input type="text" id="manifestNo" name="manifestNo" value="${fn:escapeXml(inlandManifest.manifestNo)}" />
    <span class="hint"><fmt:message key="hint.manifest-no" /></span>
  </div>
  <c:if test="${inlandManifest.netAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-manifest.net-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(inlandManifest.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:if test="${inlandManifest.netAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-manifest.net-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandManifest.currencyCode == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandManifest.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandManifest.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-manifest.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(inlandManifest.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandManifest.countryCode == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandManifest.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandManifest.countryCode == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandManifest.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(inlandManifest.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${inlandManifest.inlandRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-manifest.inland-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandManifest.grossAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-manifest.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${inlandManifest.effectiveDate gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-manifest.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${inlandManifest.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-manifest.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(inlandManifest.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:if test="${inlandManifest.portOfLoading gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-manifest.port-of-loading.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(inlandManifest.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
