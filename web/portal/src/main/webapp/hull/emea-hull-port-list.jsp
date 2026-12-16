<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-hull-port-list: emea hull port ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Hull Port" />
</jsp:include>
<div class="qnm-page qnm-emea-hull-port">
  <h1>Emea Hull Port</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Port no</th>
      <th>Hull ref</th>
      <th>Reserve amount</th>
      <th>Container count</th>
      <th>Gross amount</th>
      <th>Lien flag</th>
      <th>Updated ts</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaHullPortList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.portNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="portNo">Port no</label>
    <input type="text" id="portNo" name="portNo" value="${fn:escapeXml(emeaHullPort.portNo)}" />
    <span class="hint"><fmt:message key="hint.port-no" /></span>
  </div>
  <c:if test="${emeaHullPort.cargoClass gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-hull-port.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${emeaHullPort.grossAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-hull-port.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaHullPort.lienFlag gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-hull-port.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${emeaHullPort.hullRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-hull-port.hull-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portNo">Port no</label>
    <input type="text" id="portNo" name="portNo" value="${fn:escapeXml(emeaHullPort.portNo)}" />
    <span class="hint"><fmt:message key="hint.port-no" /></span>
  </div>
  <c:if test="${emeaHullPort.hullRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-hull-port.hull-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(emeaHullPort.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(emeaHullPort.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="portNo">Port no</label>
    <input type="text" id="portNo" name="portNo" value="${fn:escapeXml(emeaHullPort.portNo)}" />
    <span class="hint"><fmt:message key="hint.port-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(emeaHullPort.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${emeaHullPort.cargoClass gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-hull-port.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(emeaHullPort.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:if test="${emeaHullPort.portOfLoading gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-hull-port.port-of-loading.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaHullPort.grossAmount == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaHullPort.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaHullPort.portNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-hull-port.port-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(emeaHullPort.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${emeaHullPort.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-hull-port.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${emeaHullPort.grossAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-hull-port.gross-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaHullPort.hullRef == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaHullPort.hullRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
