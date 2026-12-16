<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-port-search: storage port before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Storage Port" />
</jsp:include>
<div class="qnm-page qnm-storage-port">
  <h1>Storage Port</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Port no</th>
      <th>Storage ref</th>
      <th>Country code</th>
      <th>Updated ts</th>
      <th>Created by</th>
      <th>Cargo class</th>
      <th>Quantity</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${storagePortList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.portNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td><c:out value="${row.quantity}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(storagePort.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:if test="${storagePort.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-port.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(storagePort.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="portNo">Port no</label>
    <input type="text" id="portNo" name="portNo" value="${fn:escapeXml(storagePort.portNo)}" />
    <span class="hint"><fmt:message key="hint.port-no" /></span>
  </div>
  <c:if test="${storagePort.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-port.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(storagePort.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:if test="${storagePort.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-port.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storagePort.countryCode == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storagePort.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storagePort.updatedTs gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-port.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${storagePort.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-port.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${storagePort.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-port.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${storagePort.cargoClass gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-port.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(storagePort.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:if test="${storagePort.portNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-port.port-no.notice" />
    </div>
  </c:if>
  <c:if test="${storagePort.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-port.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${storagePort.voyageRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-port.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${storagePort.countryCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-port.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(storagePort.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${storagePort.treatyRef == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storagePort.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storagePort.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-port.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${storagePort.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-port.cargo-class.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storagePort.portNo == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storagePort.portNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storagePort.portNo == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storagePort.portNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storagePort.updatedTs gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-port.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${storagePort.storageRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-port.storage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portNo">Port no</label>
    <input type="text" id="portNo" name="portNo" value="${fn:escapeXml(storagePort.portNo)}" />
    <span class="hint"><fmt:message key="hint.port-no" /></span>
  </div>
  <c:if test="${storagePort.countryCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-port.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storagePort.cargoClass == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storagePort.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storagePort.voyageRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-port.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="storageRef">Storage ref</label>
    <input type="text" id="storageRef" name="storageRef" value="${fn:escapeXml(storagePort.storageRef)}" />
    <span class="hint"><fmt:message key="hint.storage-ref" /></span>
  </div>
  <c:if test="${storagePort.countryCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-port.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="storageRef">Storage ref</label>
    <input type="text" id="storageRef" name="storageRef" value="${fn:escapeXml(storagePort.storageRef)}" />
    <span class="hint"><fmt:message key="hint.storage-ref" /></span>
  </div>
  <c:if test="${storagePort.portNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-port.port-no.notice" />
    </div>
  </c:if>
  <c:if test="${storagePort.updatedTs gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-port.updated-ts.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
