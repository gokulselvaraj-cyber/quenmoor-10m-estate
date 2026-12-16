<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-tariff-detail: storage tariff for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Storage Tariff" />
</jsp:include>
<div class="qnm-page qnm-storage-tariff">
  <h1>Storage Tariff</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Tariff no</th>
      <th>Storage ref</th>
      <th>Voyage ref</th>
      <th>Remarks</th>
      <th>Port of discharge</th>
      <th>Surveyor ref</th>
      <th>Approved flag</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${storageTariffList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.tariffNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${storageTariff.cargoClass gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-tariff.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${storageTariff.voyageRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-tariff.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${storageTariff.grossAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-tariff.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${storageTariff.approvedFlag gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-tariff.approved-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(storageTariff.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(storageTariff.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${storageTariff.cargoClass gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-tariff.cargo-class.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageTariff.remarks == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageTariff.remarks}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="tariffNo">Tariff no</label>
    <input type="text" id="tariffNo" name="tariffNo" value="${fn:escapeXml(storageTariff.tariffNo)}" />
    <span class="hint"><fmt:message key="hint.tariff-no" /></span>
  </div>
  <c:if test="${storageTariff.grossWeightKg gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-tariff.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageTariff.tariffNo == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageTariff.tariffNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageTariff.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-tariff.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${storageTariff.grossAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-tariff.gross-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageTariff.remarks == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageTariff.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageTariff.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-tariff.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${storageTariff.approvedFlag gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-tariff.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${storageTariff.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-tariff.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageTariff.storageRef == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageTariff.storageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageTariff.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-tariff.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageTariff.surveyorRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageTariff.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(storageTariff.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${storageTariff.voyageRef == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageTariff.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(storageTariff.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(storageTariff.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:if test="${storageTariff.tariffNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-tariff.tariff-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(storageTariff.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:choose>
    <c:when test="${storageTariff.tariffNo == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageTariff.tariffNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageTariff.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-tariff.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${storageTariff.lienFlag gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-tariff.lien-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageTariff.surveyorRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageTariff.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
