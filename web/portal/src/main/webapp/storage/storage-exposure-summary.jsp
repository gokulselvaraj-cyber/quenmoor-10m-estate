<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-exposure-summary: storage exposure for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Storage Exposure" />
</jsp:include>
<div class="qnm-page qnm-storage-exposure">
  <h1>Storage Exposure</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Exposure no</th>
      <th>Storage ref</th>
      <th>Port of loading</th>
      <th>Vessel name</th>
      <th>Contact email</th>
      <th>Priority</th>
      <th>Cargo class</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${storageExposureList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.exposureNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${storageExposure.portOfLoading == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageExposure.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageExposure.priority == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageExposure.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageExposure.vesselName == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageExposure.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(storageExposure.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:choose>
    <c:when test="${storageExposure.contactEmail == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageExposure.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(storageExposure.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(storageExposure.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(storageExposure.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:if test="${storageExposure.priority gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-exposure.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageExposure.exposureNo == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageExposure.exposureNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageExposure.createdBy == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageExposure.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageExposure.cargoClass == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageExposure.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageExposure.vesselName gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-exposure.vessel-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageExposure.portOfLoading == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageExposure.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageExposure.storageRef == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageExposure.storageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageExposure.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-exposure.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageExposure.cargoClass == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageExposure.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageExposure.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-exposure.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageExposure.contactEmail == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageExposure.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageExposure.priority gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-exposure.priority.notice" />
    </div>
  </c:if>
  <c:if test="${storageExposure.insuredName gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-exposure.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${storageExposure.storageRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-exposure.storage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${storageExposure.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-exposure.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(storageExposure.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:choose>
    <c:when test="${storageExposure.effectiveDate == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageExposure.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(storageExposure.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(storageExposure.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${storageExposure.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-exposure.cargo-class.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
