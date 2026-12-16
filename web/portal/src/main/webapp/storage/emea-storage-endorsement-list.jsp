<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-storage-endorsement-list: emea storage endorsement so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Storage Endorsement" />
</jsp:include>
<div class="qnm-page qnm-emea-storage-endorsement">
  <h1>Emea Storage Endorsement</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Endorsement no</th>
      <th>Storage ref</th>
      <th>Cargo class</th>
      <th>Created ts</th>
      <th>Voyage ref</th>
      <th>Lien flag</th>
      <th>Approved flag</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaStorageEndorsementList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.endorsementNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${emeaStorageEndorsement.lienFlag == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageEndorsement.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaStorageEndorsement.createdTs == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageEndorsement.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(emeaStorageEndorsement.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${emeaStorageEndorsement.cargoClass gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-endorsement.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageEndorsement.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-storage-endorsement.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(emeaStorageEndorsement.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${emeaStorageEndorsement.updatedTs gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-endorsement.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(emeaStorageEndorsement.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:if test="${emeaStorageEndorsement.treatyRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-endorsement.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageEndorsement.portOfDischarge gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-endorsement.port-of-discharge.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(emeaStorageEndorsement.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${emeaStorageEndorsement.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-endorsement.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaStorageEndorsement.treatyRef == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageEndorsement.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(emeaStorageEndorsement.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaStorageEndorsement.approvedFlag == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageEndorsement.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaStorageEndorsement.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-storage-endorsement.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaStorageEndorsement.voyageRef == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageEndorsement.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaStorageEndorsement.createdTs == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageEndorsement.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaStorageEndorsement.treatyRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-storage-endorsement.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageEndorsement.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-storage-endorsement.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageEndorsement.portOfDischarge gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-storage-endorsement.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageEndorsement.portOfDischarge gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-endorsement.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageEndorsement.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-endorsement.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(emeaStorageEndorsement.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${emeaStorageEndorsement.storageRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-endorsement.storage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaStorageEndorsement.cargoClass == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageEndorsement.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaStorageEndorsement.updatedTs gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-endorsement.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="storageRef">Storage ref</label>
    <input type="text" id="storageRef" name="storageRef" value="${fn:escapeXml(emeaStorageEndorsement.storageRef)}" />
    <span class="hint"><fmt:message key="hint.storage-ref" /></span>
  </div>
  <c:if test="${emeaStorageEndorsement.updatedTs gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-storage-endorsement.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageEndorsement.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-storage-endorsement.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageEndorsement.lienFlag gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-endorsement.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageEndorsement.approvedFlag gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-endorsement.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageEndorsement.quantity gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-endorsement.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaStorageEndorsement.approvedFlag == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageEndorsement.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaStorageEndorsement.vesselName gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-endorsement.vessel-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaStorageEndorsement.treatyRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageEndorsement.treatyRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
