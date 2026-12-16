<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-lineslip-summary: liability lineslip ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Liability Lineslip" />
</jsp:include>
<div class="qnm-page qnm-liability-lineslip">
  <h1>Liability Lineslip</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Lineslip no</th>
      <th>Liability ref</th>
      <th>Insured name</th>
      <th>Status code</th>
      <th>Country code</th>
      <th>Peril code</th>
      <th>Rate pct</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${liabilityLineslipList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.lineslipNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${liabilityLineslip.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-lineslip.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(liabilityLineslip.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:if test="${liabilityLineslip.liabilityRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-lineslip.liability-ref.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityLineslip.lineslipNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-lineslip.lineslip-no.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityLineslip.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-lineslip.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityLineslip.portOfLoading gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-lineslip.port-of-loading.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(liabilityLineslip.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(liabilityLineslip.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${liabilityLineslip.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-lineslip.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityLineslip.cargoClass gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-lineslip.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityLineslip.liabilityRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-lineslip.liability-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityLineslip.countryCode == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityLineslip.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityLineslip.lineslipNo == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityLineslip.lineslipNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityLineslip.liabilityRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-lineslip.liability-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityLineslip.statusCode == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityLineslip.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(liabilityLineslip.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityLineslip.liabilityRef == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityLineslip.liabilityRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(liabilityLineslip.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${liabilityLineslip.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-lineslip.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(liabilityLineslip.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityLineslip.insuredName == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityLineslip.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityLineslip.statusCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-lineslip.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityLineslip.countryCode == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityLineslip.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityLineslip.perilCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-lineslip.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lineslipNo">Lineslip no</label>
    <input type="text" id="lineslipNo" name="lineslipNo" value="${fn:escapeXml(liabilityLineslip.lineslipNo)}" />
    <span class="hint"><fmt:message key="hint.lineslip-no" /></span>
  </div>
  <c:if test="${liabilityLineslip.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-lineslip.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityLineslip.portOfLoading gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-lineslip.port-of-loading.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityLineslip.perilCode == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityLineslip.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(liabilityLineslip.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(liabilityLineslip.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
