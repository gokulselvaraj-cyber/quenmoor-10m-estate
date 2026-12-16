<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-tariff-search: inland tariff when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Inland Tariff" />
</jsp:include>
<div class="qnm-page qnm-inland-tariff">
  <h1>Inland Tariff</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Tariff no</th>
      <th>Inland ref</th>
      <th>Treaty ref</th>
      <th>Port of loading</th>
      <th>Effective date</th>
      <th>Insured name</th>
      <th>Lien flag</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${inlandTariffList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.tariffNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${inlandTariff.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-tariff.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${inlandTariff.treatyRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-tariff.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(inlandTariff.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:if test="${inlandTariff.lienFlag gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-tariff.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(inlandTariff.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(inlandTariff.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(inlandTariff.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <c:if test="${inlandTariff.inlandRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-tariff.inland-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandTariff.grossWeightKg == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandTariff.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandTariff.lienFlag == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandTariff.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandTariff.grossWeightKg gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-tariff.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandTariff.treatyRef == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandTariff.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandTariff.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-tariff.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${inlandTariff.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-tariff.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(inlandTariff.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <c:if test="${inlandTariff.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-tariff.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${inlandTariff.priority gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-tariff.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="tariffNo">Tariff no</label>
    <input type="text" id="tariffNo" name="tariffNo" value="${fn:escapeXml(inlandTariff.tariffNo)}" />
    <span class="hint"><fmt:message key="hint.tariff-no" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandTariff.inlandRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandTariff.inlandRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandTariff.insuredName gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-tariff.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${inlandTariff.priority gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-tariff.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(inlandTariff.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:if test="${inlandTariff.treatyRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-tariff.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandTariff.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-tariff.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${inlandTariff.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-tariff.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandTariff.portOfLoading == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandTariff.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandTariff.inlandRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-tariff.inland-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(inlandTariff.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:if test="${inlandTariff.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-tariff.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandTariff.inlandRef == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandTariff.inlandRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandTariff.effectiveDate == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandTariff.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandTariff.insuredName gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-tariff.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandTariff.insuredName == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandTariff.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandTariff.treatyRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandTariff.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandTariff.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-tariff.contact-email.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
