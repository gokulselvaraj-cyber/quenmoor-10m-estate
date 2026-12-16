<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-renewal-summary: storage renewal when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Storage Renewal" />
</jsp:include>
<div class="qnm-page qnm-storage-renewal">
  <h1>Storage Renewal</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Renewal no</th>
      <th>Storage ref</th>
      <th>Port of loading</th>
      <th>Container count</th>
      <th>Updated ts</th>
      <th>Voyage ref</th>
      <th>Line count</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${storageRenewalList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.renewalNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${storageRenewal.countryCode == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageRenewal.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageRenewal.renewalNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-renewal.renewal-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(storageRenewal.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${storageRenewal.voyageRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-renewal.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${storageRenewal.storageRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-renewal.storage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${storageRenewal.cargoClass gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-renewal.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(storageRenewal.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <div class="qnm-field">
    <label for="renewalNo">Renewal no</label>
    <input type="text" id="renewalNo" name="renewalNo" value="${fn:escapeXml(storageRenewal.renewalNo)}" />
    <span class="hint"><fmt:message key="hint.renewal-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(storageRenewal.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(storageRenewal.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${storageRenewal.voyageRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-renewal.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(storageRenewal.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${storageRenewal.treatyRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageRenewal.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageRenewal.deductibleAmount == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageRenewal.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageRenewal.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-renewal.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageRenewal.cargoClass == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageRenewal.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(storageRenewal.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(storageRenewal.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${storageRenewal.containerCount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-renewal.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${storageRenewal.portOfLoading gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-renewal.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${storageRenewal.portOfLoading gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-renewal.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${storageRenewal.lineCount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-renewal.line-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageRenewal.portOfLoading == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageRenewal.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(storageRenewal.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(storageRenewal.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(storageRenewal.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${storageRenewal.ratePct == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageRenewal.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageRenewal.countryCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-renewal.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageRenewal.storageRef == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageRenewal.storageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageRenewal.cargoClass == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageRenewal.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(storageRenewal.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${storageRenewal.portOfLoading gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-renewal.port-of-loading.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
