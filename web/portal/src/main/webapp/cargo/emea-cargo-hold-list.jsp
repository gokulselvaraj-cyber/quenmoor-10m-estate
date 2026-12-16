<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-cargo-hold-list: emea cargo hold ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Cargo Hold" />
</jsp:include>
<div class="qnm-page qnm-emea-cargo-hold">
  <h1>Emea Cargo Hold</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Hold no</th>
      <th>Cargo ref</th>
      <th>Treaty ref</th>
      <th>Contact email</th>
      <th>Updated ts</th>
      <th>Cargo class</th>
      <th>Lien flag</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaCargoHoldList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.holdNo}" /></td>
          <td><c:out value="${row.cargoRef}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${emeaCargoHold.reserveAmount == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaCargoHold.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaCargoHold.cancelledFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-cargo-hold.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaCargoHold.insuredName == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaCargoHold.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(emeaCargoHold.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="holdNo">Hold no</label>
    <input type="text" id="holdNo" name="holdNo" value="${fn:escapeXml(emeaCargoHold.holdNo)}" />
    <span class="hint"><fmt:message key="hint.hold-no" /></span>
  </div>
  <c:if test="${emeaCargoHold.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-cargo-hold.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaCargoHold.contactEmail == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaCargoHold.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(emeaCargoHold.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(emeaCargoHold.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaCargoHold.cargoRef == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaCargoHold.cargoRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaCargoHold.cargoClass gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-cargo-hold.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoHold.cargoRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-cargo-hold.cargo-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoHold.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-cargo-hold.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoHold.portOfLoading gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-cargo-hold.port-of-loading.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(emeaCargoHold.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:if test="${emeaCargoHold.cargoClass gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-cargo-hold.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(emeaCargoHold.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(emeaCargoHold.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(emeaCargoHold.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${emeaCargoHold.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-cargo-hold.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoHold.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-cargo-hold.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoHold.cargoClass gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-cargo-hold.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoRef">Cargo ref</label>
    <input type="text" id="cargoRef" name="cargoRef" value="${fn:escapeXml(emeaCargoHold.cargoRef)}" />
    <span class="hint"><fmt:message key="hint.cargo-ref" /></span>
  </div>
  <c:if test="${emeaCargoHold.cargoClass gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-cargo-hold.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(emeaCargoHold.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:if test="${emeaCargoHold.lienFlag gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-cargo-hold.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(emeaCargoHold.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${emeaCargoHold.cargoClass gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-cargo-hold.cargo-class.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaCargoHold.cargoClass == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaCargoHold.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaCargoHold.insuredName == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaCargoHold.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaCargoHold.portOfLoading == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaCargoHold.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(emeaCargoHold.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(emeaCargoHold.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:if test="${emeaCargoHold.portOfLoading gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-cargo-hold.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${emeaCargoHold.portOfLoading gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-cargo-hold.port-of-loading.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaCargoHold.insuredName == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaCargoHold.insuredName}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
